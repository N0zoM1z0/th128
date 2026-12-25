#include "ReplayFile.hpp"

#include "AsciiScreenDraw.hpp"
#include "CleanBatchB.hpp"
#include "FileSystem.hpp"
#include "OpusWave02.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayManagerLifetime.hpp"
#include "ReplayScoreWave.hpp"
#include "ScoreCipher.hpp"
#include "ScorePersistence.hpp"
#include "Supervisor.hpp"
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

namespace th128 {
extern ReplayManagerView *g_ReplayManager;              // 0x004B8A84
extern const char *g_ReplayRouteNames[7];              // 0x004B1D08

ReplayManagerView *__stdcall LoadReplaySlot(const char *path)
{
    ReplayManagerView *replay = new ReplayManagerView();
    RibReplayMgr *loaded = reinterpret_cast<RibReplayMgr *>(replay);
    loaded->mode = 2;
    if (loaded->LoadReplay(path) != 0) {
        delete replay;
        return NULL;
    }
    return replay;
}

namespace {
// Recording view. Playback uses the separate slots at +0x138.
#pragma pack(push, 4)
struct ReplaySaveHeader {
    char name[10];
    unsigned char flags;
    unsigned char reserved;
    __time64_t timestamp;
    int score;
    unsigned char playerData[0x3C];
    float slowRate;
    int stageCount;
    int route;
    int field60;
    int rank;
    int clearStage;
    int field6C;
};
#pragma pack(pop)

struct ReplayRecording {
    unsigned char unknown000[0x18];
    RibFileHeader *fileHeader;
    ReplaySaveHeader *header;
    RibStageHeader *stages[17];
    PrReplayChunkNode stageChunks[17];
    PrReplayChunkNode *activeChunk;
    unsigned char unknown134[0x3AC - 0x134];
    int stage;
    unsigned int flags;
};

struct ReplayUserChunk {
    unsigned int magic;
    DWORD size;
    unsigned char type;
    unsigned char reserved[3];
};

static_assert(sizeof(ReplaySaveHeader) == 0x70, "replay save header");
static_assert(sizeof(RibStageHeader) == 0x90, "replay stage header");
static_assert(offsetof(ReplayRecording, stageChunks) == 0x64, "replay stage lists");
static_assert(offsetof(ReplayRecording, activeChunk) == 0x130, "replay active chunk");
static_assert(offsetof(ReplayRecording, stage) == 0x3AC, "recording stage");
static_assert(offsetof(ReplayRecording, flags) == 0x3B0, "recording flags");
static_assert(sizeof(ReplayUserChunk) == 12, "replay USER prefix");

__forceinline void CloseReplayStream()
{
    CloseHandle(g_StreamFileHandle);
    g_Supervisor.LeaveCriticalSection(2);
}

// Inlined FileSystem::WriteStream (0x0046A160) body.
__forceinline int WriteReplayBlock(const void *data, unsigned int size)
{
    if (g_StreamFileHandle == INVALID_HANDLE_VALUE)
        return -1;
    DWORD written;
    WriteFile(g_StreamFileHandle, data, size, &written, NULL);
    if (size != written) {
        CloseReplayStream();
        return -2;
    }
    return 0;
}

// Same bodies as the PrReplayChunk accessors at 0x004423C0..0x00442439.
inline int ChunkInputCount(PrReplayChunk *chunk) { return (int)(chunk->inputPtr1518 - chunk->inputs); }
inline int ChunkInputBytes(PrReplayChunk *chunk) { return (int)((chunk->inputPtr1518 - chunk->inputs) * 6); }
inline int ChunkFpsBytes(PrReplayChunk *chunk) { return (int)(chunk->fpsPtr18A0 - chunk->fpsBytes151C); }
inline int ChunkTotalBytes(PrReplayChunk *chunk) { return (int)((chunk->inputPtr1518 - chunk->inputs) * 6 + (chunk->fpsPtr18A0 - chunk->fpsBytes151C)); }
inline int ChunkPush(PrReplayChunk *chunk, unsigned short a, unsigned short b, unsigned short c)
{
    chunk->inputPtr1518->a = a;
    chunk->inputPtr1518->b = b;
    chunk->inputPtr1518->c = c;
    ++chunk->inputPtr1518;
    return (chunk->inputPtr1518 - chunk->inputs) >= 900;
}
} // namespace

int ReplayPlayerName::SaveReplay(const char *filename, int finishStage) const
{
    char path[256];
    ReplayRecording *replay = reinterpret_cast<ReplayRecording *>(g_ReplayManager);
    int firstStage = 0;
    int lastStage = 0;

    strcpy(replay->header->name, text);
    for (int i = static_cast<int>(strlen(text)); i < 8; ++i)
        replay->header->name[i] = ' ';

    if ((replay->flags & 1) == 0 && finishStage != 0) {
        PrReplayChunk *chunk = static_cast<PrReplayChunk *>(replay->activeChunk->owner);
        if (ChunkPush(chunk, 0xFFFF, 0xFFFF, 0xFFFF))
            replay->activeChunk = reinterpret_cast<PrReplayChunkNode *>(
                reinterpret_cast<CbbReplayMgr *>(replay)->AllocStageBlock(replay->stage));
    }

    sprintf(path, "replay/%s", filename);

    int stageCount = 0;
    int totalSize = sizeof(ReplaySaveHeader);
    for (int i = 0; i < 17; ++i) {
        if (replay->stages[i] == NULL)
            continue;
        if (firstStage == 0)
            firstStage = i;
        lastStage = i;
        if ((replay->flags & 1) == 0)
            replay->stages[i]->dataSize = 0;
        totalSize += sizeof(RibStageHeader);
        for (PrReplayChunkNode *node = replay->stageChunks[i].next; node; node = node->next) {
            totalSize += ChunkTotalBytes(static_cast<PrReplayChunk *>(node->owner));
            if ((replay->flags & 1) == 0) {
                replay->stages[i]->dataSize += ChunkTotalBytes(static_cast<PrReplayChunk *>(node->owner));
                replay->stages[i]->frameCount += ChunkInputCount(static_cast<PrReplayChunk *>(node->owner));
            }
        }
        ++stageCount;
    }
    replay->header->stageCount = stageCount;
    replay->header->score = g_RibGameState.score;
    float ratio = g_Ow2FrameStats->GetSlowRatio();
    replay->header->slowRate = static_cast<float>(100.0 - ratio * 100.0);

    unsigned char *raw = static_cast<unsigned char *>(malloc(totalSize));
    *reinterpret_cast<ReplaySaveHeader *>(raw) = *replay->header;
    totalSize = sizeof(ReplaySaveHeader);
    for (int i = 0; i < 17; ++i) {
        if (replay->stages[i] == NULL)
            continue;
        *reinterpret_cast<RibStageHeader *>(raw + totalSize) = *replay->stages[i];
        totalSize += sizeof(RibStageHeader);
        for (PrReplayChunkNode *node = replay->stageChunks[i].next; node; node = node->next) {
            PrReplayChunk *chunk = static_cast<PrReplayChunk *>(node->owner);
            memcpy(raw + totalSize, chunk->inputs, ChunkInputBytes(chunk));
            totalSize += ChunkInputBytes(chunk);
        }
        for (PrReplayChunkNode *node = replay->stageChunks[i].next; node; node = node->next) {
            PrReplayChunk *chunk = static_cast<PrReplayChunk *>(node->owner);
            memcpy(raw + totalSize, chunk->fpsBytes151C, ChunkFpsBytes(chunk));
            totalSize += ChunkFpsBytes(chunk);
        }
    }

    unsigned int packedSize;
    unsigned char *packed = CompressScoreData(raw, totalSize, &packedSize);
    free(raw);
    EncryptScoreBlocks(packed, packedSize, 0x7D, 0x36, 0x80, packedSize);
    EncryptScoreBlocks(packed, packedSize, 0x5E, 0xE7, 0x800, packedSize);
    replay->fileHeader->origSize = totalSize;
    replay->fileHeader->compSize = packedSize;
    replay->fileHeader->userdataOffset = replay->fileHeader->compSize + sizeof(RibFileHeader);

    _chdir(g_RswAppDataDir);
    FileSystem::OpenWriteStream(path);
    WriteReplayBlock(replay->fileHeader, sizeof(RibFileHeader));
    WriteReplayBlock(packed, packedSize);
    if (packed != NULL)
        free(packed);

    ReplayUserChunk *user = static_cast<ReplayUserChunk *>(malloc(0xFFFF));
    memset(user, 0, 0xFFFF);
    user->magic = 0x52455355; // USER
    user->type = 0;
    char *out = reinterpret_cast<char *>(user + 1);
    out += sprintf(out, "\x93\x8c\x95\xfb\x90\xaf\x98@\x91" "D \x83\x8a\x83\x76\x83\x8c\x83" "C\x83t\x83@\x83" "C\x83\x8b\x8f\xee\x95\xf1\r\n");
    out += sprintf(out, "Version %s\r\n", "1.00a");
    out += sprintf(out, "Name %s\r\n", replay->header->name);
    tm *date = localtime(&replay->header->timestamp);
    out += sprintf(out, "Date %.2d/%.2d/%.2d %.2d:%.2d\r\n",
                   date->tm_year % 100, date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min);
    out += sprintf(out, "Route %s\r\n", g_ReplayRouteNames[replay->header->route]);
    out += sprintf(out, "Rank %s\r\n", g_AsRouteNames[replay->header->rank]);
    if (replay->header->clearStage > 16) {
        if (firstStage == 7)
            out += sprintf(out, "Extra Stage Clear\r\n");
        else
            out += sprintf(out, "Stage All Clear\r\n");
    } else if (firstStage == lastStage) {
        if (firstStage == 7)
            out += sprintf(out, "Extra Stage\r\n");
        else
            out += sprintf(out, "Stage %d\r\n", firstStage);
    } else {
        out += sprintf(out, "Stage %d \x81` %d\r\n", firstStage, lastStage);
    }
    out += sprintf(out, "Score %d\r\n", replay->header->score);
    out += sprintf(out, "Slow Rate %2.2f\r\n", static_cast<double>(replay->header->slowRate));
    ++out;
    if ((out - reinterpret_cast<char *>(user)) % 4 != 0)
        out += 4 - (out - reinterpret_cast<char *>(user)) % 4;
    user->size = out - reinterpret_cast<char *>(user);
    WriteReplayBlock(user, user->size);

    memset(user, 0, 0xFFFF);
    user->magic = 0x52455355;
    user->type = 1;
    out = reinterpret_cast<char *>(user + 1);
    out += sprintf(out, "\x83R\x83\x81\x83\x93\x83g\x82\xf0\x8f\x91\x82\xaf\x82\xdc\x82\xb7");
    ++out;
    if ((out - reinterpret_cast<char *>(user)) % 4 != 0)
        out += 4 - (out - reinterpret_cast<char *>(user)) % 4;
    user->size = out - reinterpret_cast<char *>(user);
    WriteReplayBlock(user, user->size);

    free(user);
    if (g_StreamFileHandle != INVALID_HANDLE_VALUE)
        CloseReplayStream();
    _chdir(g_RswGameDir);
    replay->flags |= 1;
    return 0;
}
} // namespace th128
