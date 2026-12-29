#include "GameThreadShutdown.hpp"
#include "InterpBatch1.hpp"
#include "GameThreadStartup.hpp"
#include "MotherCallbacks.hpp"
#include "MotherShutdown.hpp"
#include "PauseVmCreation.hpp"
#include "LowFpuWaveB.hpp"
#include "LowFpuWaveC.hpp"
#include "SceneFlash.hpp"
#include "ReplayWave1.hpp"
#include "GuiStageCleanup.hpp"
#include "EhBatchF.hpp"
#include "LifecycleWaveA.hpp"
#include "LifecycleWaveB.hpp"
#include "ItemWave1.hpp"
#include "GuiCoreWave.hpp"
#include "StageGameWave.hpp"
#include "MediumCleanWave.hpp"
#include "Supervisor.hpp"
#include "CleanBatchC.hpp"
#include "CleanBatchE.hpp"
#include "GameThreadHelpers.hpp"
#include "SoundManager.hpp"
#include "DebugMenuOwnedPools.hpp"
#include <string.h>

namespace th128 {
extern SceneFlashOwner *g_ScenePrimaryOwner;

static inline void DisableShutdownPair(FrameChainOwner *owner) {
    if (owner->calcElement != NULL)
        owner->calcElement->flags &= ~2u;
    if (owner->drawElement != NULL)
        owner->drawElement->flags &= ~2u;
}

static inline void CutShutdownEntry(Chain *chain, ChainElem *entry) {
    if (entry != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(reinterpret_cast<CbcChain *>(chain), reinterpret_cast<CbcChainElem *>(entry));
        g_Supervisor.LeaveCriticalSection(0);
    }
}

void __stdcall ShutdownGameThread(FrameThreadState *frame) {
    reinterpret_cast<LfbPlayTimeObj *>(&g_StartupGame)->AccumulatePlayTime();
    SaveMotherScores();
    g_TimeScale = 1.0f;
    g_StartupGame.flags &= ~3u;
    g_StartupCounterA = 0;
    g_StartupCounterB = 0;
    if (g_FrameNextScene == 10 || g_FrameNextScene == 11) {
        IbVec3 position(384.0f, 392.0f, 0.0f);
        MotherAsciiState *ascii = g_MotherAsciiState;
        AnmId &pauseVm = ascii->pauseVm;
        if (pauseVm.id == 0) {
            AnmId created = ascii->resource->CreateVmByScript(22, reinterpret_cast<const ZunVec3 *>(&position), 23, 0);
            pauseVm = created;
        }
        if (g_StartupGame.unknown058 == g_StartupGame.stage)
            g_StartupGame.flags |= 1u;
    } else if (g_FrameNextScene == 12) {
        EnsurePauseVm(384.0f, 392.0f);
        g_StartupGame.flags |= 2u;
    } else if (g_FrameNextScene == 4) {
        goto pauseAtRight;
    } else if (g_FrameNextScene == 16) {
    pauseAtRight:
        EnsurePauseVm(480.0f, 392.0f);
    } else if (g_FrameNextScene == 14) {
        EnsurePauseVm(480.0f, 392.0f);
        if (g_StartupGame.unknown058 != g_StartupGame.stage) {
            ++g_StartupGame.metadata068;
            if (g_StartupGame.metadata068 >= 10)
                g_StartupGame.metadata068 = 9;
            g_StartupGame.flags |= 8u;
        }
        g_StartupGame.flags |= 1u;
    }
    if ((g_StartupGame.flags & 2u) == 0) {
        if (g_FrameNextScene != 15 && g_FrameNextScene != 16) {
            if (const auto owner = g_Rw1ReplayManager)
                delete owner;
        }
        if (const auto owner = g_ScenePrimaryOwner)
            delete owner;
        if (const auto owner = g_SceneFlashOwner)
            delete owner;
        if (const auto owner = g_LwbPauseOrReplay)
            delete owner;
        if (const auto owner = g_GuiStageState)
            delete owner;
        if (const auto owner = g_EbfPlayer)
            delete owner;
        if (const auto owner = g_DebugMenuBulletPool)
            delete owner;
        if (const auto owner = g_DebugMenuItemPool)
            delete owner;
        if (const auto owner = g_LwaLaserMgr)
            delete owner;
        if (const auto owner = g_McwSoundTest)
            delete owner;
    } else {
        GuiStageState::CleanupForStageChange();
        if (const auto owner = g_SceneFlashOwner)
            delete owner;
        g_SceneFlashOwner = g_ScenePrimaryOwner;
        DisableShutdownPair(reinterpret_cast<FrameChainOwner *>(g_LwbPauseOrReplay));
        DisableShutdownPair(reinterpret_cast<FrameChainOwner *>(g_DebugMenuBulletPool));
        Rw1ReplayManager *replay = g_Rw1ReplayManager;
        if (replay->calcChain2 != NULL)
            reinterpret_cast<ChainElem *>(replay->calcChain2)->flags &= ~2u;
        if (replay->drawChain != NULL)
            reinterpret_cast<ChainElem *>(replay->drawChain)->flags &= ~2u;
        DebugMenuItemPool *items = g_DebugMenuItemPool;
        memset(items->entries, 0, sizeof(items->entries));
        items->field1CAB18 = 0;
        items->field1CAB20 = 0;
    }
    if ((g_StartupGame.flags & 9u) == 0) {
        if (const auto owner = g_LwaEnemyMgr)
            delete owner;
    } else {
        LwaEnemyPreCleanup(g_LwaEnemyMgr);
    }
    if (const auto owner = g_SgwItemMgr)
        delete owner;
    GcwEnemyFlagMgr *background = g_GcwEnemyFlagMgr;
    if (background != NULL) {
        background->Cleanup();
        ::operator delete(background);
    }
    LwaCardInf *card = g_LwaCardInf;
    if (card != NULL) {
        card->Shutdown();
        ::operator delete(card);
    }
    LwbIceObj *ice = g_LwbIceObj;
    if (ice != NULL) {
        ice->Shutdown();
        ::operator delete(ice);
    }
    CutShutdownEntry(g_Chain, frame->calcElement);
    CutShutdownEntry(g_Chain, frame->drawElement);
    g_FrameThread = NULL;
    if ((g_StartupGame.flags & 0x22u) == 0) {
        if ((g_Supervisor.textureFormatFlags & 0x10u) != 0)
            g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
        else
            g_SoundManager.EnqueueBgmCommand(3, 0, "dummy");
    }
    GtStopAllSoundBuffers();
    const char complete = static_cast<char>(*reinterpret_cast<const char *>(&g_StartupGame.flags) & 1);
    g_LfcClearColor = complete ? 0 : 0xFF000000u;
    g_CbeFlag4d2ad4 = 1;
}
}
