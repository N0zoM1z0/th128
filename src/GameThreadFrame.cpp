#include "GameThreadFrame.hpp"
#include "GameThreadHelpers.hpp"
#include "StageInterp.hpp"
#include "EnemySpawn.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "OpusWave06.hpp"
#include "OpusWave08.hpp"
#include "OpusWave13.hpp"
#include "OpusWave14.hpp"
#include "CardInf.hpp"
#include "GuiScoreDisplay.hpp"
#include "PlayerStageReset.hpp"
#include "UpdateTimer.hpp"
#include <string.h>
#include <new>

double __cdecl GetElapsedSeconds();

namespace th128 {

static inline void EnableRequiredPair(FrameChainOwner *owner) {
    owner->calcElement->flags |= 2u;
    owner->drawElement->flags |= 2u;
}

static inline void EnableOptionalPair(FrameChainOwner *owner) {
    if (owner->calcElement != NULL)
        owner->calcElement->flags |= 2u;
    if (owner->drawElement != NULL)
        owner->drawElement->flags |= 2u;
}

static __forceinline void DestroySceneFlash() {
    SceneFlashOwner *owner = g_SceneFlashOwner;
    if (owner != NULL)
        delete owner;
}

int __stdcall RunGameThreadFrame(FrameThreadState *frame) {
    if ((g_FrameGui->flags & 0x100u) != 0 && g_FrameGui->bonusTimer.current < 120)
        return 1;
    if (frame->timer.current == 0) {
        if (g_FrameThread->replayMode == 0) {
            const double startedAt = GetElapsedSeconds();
            g_FrameGame.startedAt = startedAt;
        }
        Ow6GuiEndBonus();
        if ((frame->flags & 8u) != 0) {
            g_FrameLoader.Stop();
            g_FrameNextScene = ((~(g_FrameSessionFlags >> 13)) & 1u) | 2u;
            return 1;
        }
        StartFrameStageBackground();
        StageBgStateMini::StartFadeOut60();
        if (g_SceneFlashOwner != NULL) {
            StartSceneFlash30();
            frame->flags |= 0x800u;
            g_AnmManager->StopVmById(g_FrameGui->primaryLabel, 1);
        } else {
            frame->flags &= ~0x800u;
            Ow14ResetBulletManager();
            ResetFramePlayerState();
            EffItemMgrMini::ResetPool();
            ClearFrameEnemies(g_FrameEnemies);
            GtLaserMgr::DeleteAll();
            g_FrameGame.elapsedFrames = 0;
            g_FrameGame.stageFrames = 0;
            PrepareFrameReplay();
            EspSpawnData spawn;
            memset(&spawn, 0, sizeof(spawn));
            SpawnEnemy("main", &spawn);
            RebuildFrameGui();
            SpPauseMgr::PauseBothChains();
            PlayerStageResetState *player = g_PlayerStageReset;
            player->calcElement->flags |= 2u;
            player->drawElement->flags |= 2u;
            player->RebuildOptions();
            EnableOptionalPair(g_FrameBullets);
            EmEnemyMgr::EnableBoth();
            EnableOptionalPair(g_FrameItems);
            EnableOptionalPair(g_FrameLasers);
            EnableRequiredPair(g_FrameOwner4B8940);
            EnableOptionalPair(g_FrameOwner4B892C);
            EnableRequiredPair(g_FrameOwner4B8A90);
            CardInf::EnableChains();
            EnableRequiredPair(g_FrameOwner4B8938);
            if ((g_FrameGame.flags & 0x20u) == 0)
                Ow8BgmPlayHeard(0, g_FrameBgm->trackIndex);
            g_AnmManager->StopVmById(g_FrameAscii->stageVm, 1);
            Ow13StopAsciiPauseVm();
        }
    } else if (frame->timer.current == 30 && (frame->flags & 0x800u) != 0) {
        frame->flags &= ~0x800u;
        Ow14ResetBulletManager();
        ResetFramePlayerState();
        EffItemMgrMini::ResetPool();
        ClearFrameEnemies(g_FrameEnemies);
        GtLaserMgr::DeleteAll();
        g_FrameGame.elapsedFrames = 0;
        g_FrameGame.stageFrames = 0;
        PrepareFrameReplay();
        EspSpawnData spawn;
        memset(&spawn, 0, sizeof(spawn));
        SpawnEnemy("main", &spawn);
        RebuildFrameGui();
        SpPauseMgr::PauseBothChains();
        PlayerStageResetState *player = g_PlayerStageReset;
        player->calcElement->flags |= 2u;
        player->drawElement->flags |= 2u;
        player->RebuildOptions();
        EnableOptionalPair(g_FrameBullets);
        EmEnemyMgr::EnableBoth();
        EnableOptionalPair(g_FrameItems);
        EnableOptionalPair(g_FrameLasers);
        EnableRequiredPair(g_FrameOwner4B8940);
        EnableOptionalPair(g_FrameOwner4B892C);
        EnableRequiredPair(g_FrameOwner4B8A90);
        CardInf::EnableChains();
        EnableRequiredPair(g_FrameOwner4B8938);
        Ow8BgmRestart();
        Ow8BgmPlayHeard(0, g_FrameBgm->trackIndex);
        Ow13StopAsciiPauseVm();
        SetUpdateTimerCurrent(&frame->timer, 0);
    }
    if (frame->timer.current == 5)
        g_FrameStageReady = 2;
    SceneFlashOwner *transition = g_SceneFlashOwner;
    if (transition != NULL && (transition->flags & 8u) != 0) {
        DestroySceneFlash();
    }
    if ((frame->flags & 4u) != 0) {
        frame->flags |= 0x80u;
        return 1;
    }
    if ((g_FrameGame.flags & 0x20u) != 0) {
        if ((g_FramePressedButtons & 0x80303u) != 0 || (frame->flags & 0x70u) != 0)
            g_FrameNextScene = (g_FrameSessionFlags & 0x2000u) != 0 ? 2 : 4;
        if (frame->timer.current == 4140)
            Ow10CreateScreenEffect(5, 60, 0, 0, 0, 50);
        else if (frame->timer.current == 3600)
            g_FrameEffectMode.SetMode558(4);
    }
    UpdateGuiScoreDisplay();
    if ((frame->flags & 0x10u) != 0)
        return 3;
    if ((frame->flags & 0x20u) != 0)
        return 3;
    if ((frame->flags & 0x40u) != 0)
        return 3;
    if (g_FrameReplay->mode != 1) {
        if (g_FrameScoreRecords[g_FrameGame.route].activeFrames < 215999999)
            g_FrameScoreRecords[g_FrameGame.route].activeFrames += 1;
    }
    ++g_FrameGame.elapsedFrames;
    ++g_FrameGame.stageFrames;
    frame->timer.Increment();
    return 1;
}

int __fastcall GameThreadFrameCallback(void *frame) {
    return RunGameThreadFrame(static_cast<FrameThreadState *>(frame));
}

} // namespace th128
