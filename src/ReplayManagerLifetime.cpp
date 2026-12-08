#include "ReplayManagerLifetime.hpp"
#include "Supervisor.hpp"

#include <new>
#include <stddef.h>
#include <string.h>

namespace th128 {
typedef char ReplayManagerSlots[(offsetof(ReplayManagerView, slots) == 0x138) ? 1 : -1];
typedef char ReplayManagerStage[(offsetof(ReplayManagerView, stageElement) == 0x3A8) ? 1 : -1];
typedef char ReplayManagerSize[(sizeof(ReplayManagerView) == 0x4B4) ? 1 : -1];

extern ReplayManagerView *g_ReplayManager;  // 0x004B8A84

// Same C-linkage unlink declaration as the exact pool destructors (0x004686D0).
extern "C" void __fastcall UnlinkChainEntry(Chain *, ChainElem *);

namespace {
inline void CutReplayEntry(Chain *chain, ChainElem *entry)
{
    if (entry != NULL)
    {
        g_Supervisor.EnterCriticalSection(0);
        UnlinkChainEntry(chain, entry);
        g_Supervisor.LeaveCriticalSection(0);
    }
}
}

// 0x00440E80: release the replay file, chunk lists and stage buffers, then
// unregister the manager's three chain entries.
// 0x00440960: constructs the 17 stage slots (EH vector constructor), then
// clears the whole manager.
ReplayManagerView::ReplayManagerView()
{
    memset(this, 0, sizeof(*this));
}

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
    CutReplayEntry(g_Chain, calcElement);
    CutReplayEntry(g_Chain, stageElement);
    CutReplayEntry(g_Chain, drawElement);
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
