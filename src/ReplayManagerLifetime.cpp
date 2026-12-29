#include "ReplayManagerLifetime.hpp"
#include "ReplayFile.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayScoreWave.hpp"
#include "Supervisor.hpp"

#include <direct.h>
#include <new>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

namespace th128 {
typedef char ReplayManagerSlots[(offsetof(ReplayManagerView, slots) == 0x138) ? 1 : -1];
typedef char ReplayManagerStage[(offsetof(ReplayManagerView, stageElement) == 0x3A8) ? 1 : -1];
typedef char ReplayManagerSize[(sizeof(ReplayManagerView) == 0x4B4) ? 1 : -1];

extern ReplayManagerView *g_ReplayManager;  // 0x004B8A84

// Same C-linkage unlink declaration as the exact pool destructors (0x004686D0).
extern "C" void __fastcall UnlinkChainEntry(Chain *, ChainElem *);

namespace {
inline void CutReplayEntry(ChainElem *entry)
{
    if (entry != NULL)
    {
        Chain *chain = g_Chain;
        g_Supervisor.EnterCriticalSection(0);
        UnlinkChainEntry(chain, entry);
        g_Supervisor.LeaveCriticalSection(0);
    }
}
}

// 0x00440960: constructs the 17 stage slots (EH vector constructor), then
// clears the whole manager.
ReplayManagerView::ReplayManagerView()
{
    memset(this, 0, sizeof(*this));
}

// 0x004410F0: construct the temporary replay in this lifetime context so
// VC10 can inline the manager constructor and its EH vector construction.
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

// 0x00440E80: release the replay file, chunk lists and stage buffers, then
// unregister the manager's three chain entries.
ReplayManagerView::~ReplayManagerView()
{
    delete fileData;
    for (int i = 0; i < 17; ++i)
        reinterpret_cast<PrReplayList *>(this)->FreeStageChunks(i);
    delete dataHeader;
    dataHeader = NULL;
    for (int i = 0; i < 17; ++i)
    {
        delete stageData[i];
        stageData[i] = NULL;
    }
    CutReplayEntry(calcElement);
    CutReplayEntry(stageElement);
    CutReplayEntry(drawElement);
    if (this == g_ReplayManager)
        g_ReplayManager = NULL;
}

ReplayManagerView *ReplayManagerView::DestroySelf()
{
    this->~ReplayManagerView();
    operator delete(this);
    return this;
}

void __stdcall ReleaseReplayManager(ReplayManagerView *replay)
{
    delete replay;
}
}

// Title screen owner: the replay list and the loader's cancel/done flags.
struct ReplayListOwner {
    unsigned char unknown0000[0x5A34];
    th128::ReplayManagerView *replays[75];             // +5A34: 25 numbered, 50 user
    unsigned char unknown5B60[0x5BCC - 0x5B60];
    unsigned int flags;                                 // +5BCC
};

extern ReplayListOwner *g_ReplayListOwner;              // 0x004B8A9C

namespace {
__forceinline th128::ReplayManagerView *LoadListedReplay(const char *path)
{
    th128::ReplayManagerView *replay = new th128::ReplayManagerView();
    RibReplayMgr *loaded = reinterpret_cast<RibReplayMgr *>(replay);
    loaded->mode = 2;
    if (loaded->LoadReplay(path) != 0) {
        delete replay;
        return 0;
    }
    return replay;
}
}

namespace th128 {

// 0x0044B3E0: load th128_01..25.rpy and then the user replays, for the title list.
void DrawTitleMode11()
{
    ReplayListOwner *const owner = g_ReplayListOwner;
    char path[64];
    for (int i = 1; i <= 25; ++i) {
        sprintf(path, "th128_%.2d.rpy", i);
        owner->replays[i - 1] = LoadListedReplay(path);
        if (owner->flags & 4)
            break;
    }

    _chdir(g_RswAppDataDir);
    _mkdir("replay");
    _chdir("replay");

    WIN32_FIND_DATAA found;
    const HANDLE search = FindFirstFileA("th128_ud????.rpy", &found);
    if (search != INVALID_HANDLE_VALUE) {
        for (int i = 25; i < 75; ++i) {
            _chdir("../");
            owner->replays[i] = LoadListedReplay(found.cFileName);
            _chdir("replay");
            if (owner->flags & 4)
                break;
            if (!FindNextFileA(search, &found))
                break;
        }
    }
    FindClose(search);
    _chdir(g_RswGameDir);
    owner->flags = (owner->flags & ~4U) | 8U;
}

}
