#include "ReplayInitBatch.hpp"
#include "ReplayScoreWave.hpp"
#include "FileSystem.hpp"
#include "BlockCipher.hpp"
#include "PbgArchive.hpp"

#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
bool IsReplayHeaderValid(const RibFileHeader *header) {
    if (header->magic != 0x72383231)
        return false;
    if (header->version != 2)
        return false;
    return true;
}
struct ReplayLoadStorage {
    unsigned char unknown000[0x39c];
    unsigned char *unpacked39c;
};
}

int RibReplayMgr::LoadReplay(const char *filename) {
    strcpy(reinterpret_cast<char *>(this) + 0x3b4, filename);
    char path[256];
    unsigned char *packed;
    if ((g_RibGameState.flags & 0x20U) == 0) {
        _chdir(th128::g_RswAppDataDir);
        sprintf(path, "replay/%s", filename);
        if (FileSystem::FileExists(path) == 0 || FileSystem::OpenReadStream(path) != 0) {
            _chdir(th128::g_RswGameDir);
            return -1;
        }
        fileHeader = reinterpret_cast<RibFileHeader *>(FileSystem::ReadStream(sizeof(RibFileHeader)));
        if (!IsReplayHeaderValid(fileHeader)) {
            FileSystem::CloseStream();
            _chdir(th128::g_RswGameDir);
            return -1;
        }
        packed = FileSystem::ReadStream(fileHeader->compSize);
        FileSystem::CloseStream();
    } else {
        int fileSize;
        fileHeader = reinterpret_cast<RibFileHeader *>(FileSystem::OpenPath(filename, &fileSize, 0));
        packed = reinterpret_cast<unsigned char *>(fileHeader + 1);
    }
    ReplayLoadStorage *storage = reinterpret_cast<ReplayLoadStorage *>(this);
    storage->unpacked39c = static_cast<unsigned char *>(malloc(fileHeader->origSize));
    DecryptBlocks(packed, fileHeader->compSize, 0x5E, 0xE7, 0x800, fileHeader->compSize);
    DecryptBlocks(packed, fileHeader->compSize, 0x7D, 0x36, 0x80, fileHeader->compSize);
    Pbg::DecompressLzss(packed, fileHeader->compSize, storage->unpacked39c, fileHeader->origSize);
    dataHeader = reinterpret_cast<RibDataHeader *>(storage->unpacked39c);
    RibStageHeader *stage = reinterpret_cast<RibStageHeader *>(storage->unpacked39c + sizeof(RibDataHeader));
    for (int i = 0; i < (dataHeader->stageCount >= 17 ? 6 : dataHeader->stageCount); ++i) {
        slots[(short)stage->stage].stageHeader = stage;
        slots[(short)stage->stage].bufA = stage + 1;
        slots[(short)stage->stage].bufB = static_cast<unsigned char *>(slots[(short)stage->stage].bufA)
            + stage->frameCount * 6;
        stage = reinterpret_cast<RibStageHeader *>(reinterpret_cast<unsigned char *>(stage)
            + sizeof(RibStageHeader) + stage->dataSize);
    }
    if ((g_RibGameState.flags & 0x20U) == 0 && packed != NULL)
        free(packed);
    _chdir(th128::g_RswGameDir);
    return 0;
}
