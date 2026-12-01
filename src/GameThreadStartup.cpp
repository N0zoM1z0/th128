#include "GameThreadStartup.hpp"
#include "PlayerStageReset.hpp"
#include "EhBatchA.hpp"
#include "GuiStageCleanup.hpp"
#include "OpusWave08.hpp"
#include "GameThreadHelpers.hpp"
#include "CardInf.hpp"
#include "ZeroCallMedium3.hpp"
#include "CleanSmallWaveD.hpp"
#include "UpdateTimer.hpp"
#include <windows.h>

namespace th128 {

// The complete startup call sites and reviewed plain-RET factories establish
// these opaque boundaries; their bodies are separate reconstruction work.
struct StartupOwner412020;
struct StartupOwner407700;
struct StartupEnemyManager;
struct StartupOwner42A0A0;
struct StartupPauseManager;
struct StartupTextManager;
StartupOwner412020 *CreateStartupOwner412020();
StartupOwner407700 *CreateStartupOwner407700();
StartupEnemyManager *__stdcall CreateStartupEnemyManager(const char *script);
StartupOwner42A0A0 *CreateStartupOwner42A0A0();
StartupPauseManager *CreateStartupPauseManager();
StartupTextManager *CreateStartupTextManager();

void FrameThreadState::EnableChains() {
    if (calcElement != NULL)
        calcElement->flags |= 2u;
    if (drawElement != NULL)
        drawElement->flags |= 2u;
}

int RunGameThreadStartup() {
    FrameThreadState *frame = g_FrameThread;
    frame->flags |= 4u;
    while (*g_StartupAnmState >= 0) {
        if ((g_FrameSessionFlags & 0x180u) != 0)
            goto failed;
        Sleep(1);
    }
    if (g_StartupMode == 0)
        Sleep(60);
    {
        AnmVm *vm = g_StartupVm;
        if (vm->stopCallback != NULL)
            vm->stopCallback(vm, 2);
        vm->currentFrame = 2;
        g_StartupVm->Update();
    }
    g_TimeScale = 1.0f;
    g_StartupGame.elapsedFrames = 0;
    g_StartupGame.stageFrames = 0;
    g_StartupGame.field0AC = 10000;
    if (g_StartupMode == 0) {
        int best = g_StartupScores[g_StartupGame.route].ranks[g_StartupGame.rank].highScore;
        g_StartupGame.highScore = g_StartupGame.score;
        if (g_StartupGame.score <= best)
            g_StartupGame.highScore = best;
        if (g_FrameThread->replayMode == 0)
            g_StartupReplay->header->route = g_StartupGame.route;
    } else {
        if (g_StartupGame.stage == 16)
            g_StartupGame.rank = 4;
        StartupScoreRank *record = &g_StartupScores[g_StartupGame.route].ranks[g_StartupGame.rank];
        g_StartupGame.highScore = record->highScore;
        g_StartupGame.metadata06C = record->metadata;
        if ((g_StartupGame.flags & 8u) == 0)
            g_StartupGame.metadata068 = 0;
        g_StartupGame.field080 = 0;
        g_StartupGame.score = 0;
        g_StartupGame.bombs = 2;
        if (g_PlayerStageResetGui != NULL)
            CbdUpdateMeterB(g_PlayerStageResetGui, 2, g_StartupGame.bombPieces);
        g_StartupGame.initialPowerMinimum = g_StartupInitialPowerMinimum[g_StartupGame.rank] * 100;
        g_StartupGame.initialPowerMaximum = g_StartupInitialPowerMaximum[g_StartupGame.rank] * 100;
        g_StartupGame.bombPieces = 0;
        const double powerUnits = g_StartupGame.initialPowerMinimum / 100.0;
        const float power = (float)powerUnits;
        g_StartupGame.powerThreshold = (int)(100.0 * power);
        g_StartupGame.powerTime = 0.0f;
        g_StartupGame.field0A4 = 20000;
        g_StartupGame.field0A8 = 0;
        g_StartupGame.field0B0 = 0;
        g_StartupGame.lifePieces = 0;
        if ((g_StartupGame.flags & 0x10u) == 0)
            g_StartupGame.lives = 2;
        else if (g_StartupGame.configuredLives == 0)
            g_StartupGame.lives = 9;
        else
            g_StartupGame.lives = g_StartupGame.configuredLives - 1;
        if (EbaCreatePlayer() == NULL)
            goto failed;
        if (g_StartupGame.stage == 1 || g_StartupGame.stage == 6 ||
            g_StartupGame.stage == 11 || g_StartupGame.stage == 16)
            g_StartupGame.power = 0;
        else if ((g_StartupGame.flags & 8u) != 0)
            g_StartupGame.power = 400;
        else
            g_StartupGame.power = 200;
        if (g_StartupGame.powerMinimum < g_StartupGame.power)
            g_StartupGame.power = g_StartupGame.powerMinimum;
        else if (g_StartupGame.powerMaximum > g_StartupGame.power)
            g_StartupGame.power = g_StartupGame.powerMaximum;
        g_PlayerStageReset->RebuildOptions();
        g_StartupGame.flags &= ~4u;
        if (frame->replayMode == 0) {
            int *plays = &g_StartupScores[g_StartupGame.route].plays;
            if (*plays < 99999)
                ++*plays;
        }
        g_StartupGame.powerDelta = (g_StartupGame.flags & 8u) != 0 ? -512 : 0;
        g_StartupGame.extendIndex = 0;
    }
    if (!g_StartupGame.timer.initialized) {
        g_StartupGame.timer.initialized = 1;
        g_StartupGame.timer.gameSpeed = &g_TimeScale;
    }
    g_StartupGame.timer.current = 0;
    g_StartupGame.timer.currentF = 0.0f;
    g_StartupGame.timer.previous = -1;
    frame->calcElement = g_Chain->CreateAndRegisterCalc(GameThreadFrameCallback, frame, 11);
    frame->drawElement = g_Chain->CreateAndRegisterDraw(GameThreadStartupDrawCallback, frame, 62);
    static_cast<GlwConfig &>(frame->settings) = g_StartupSettings;
    frame->unknown004 = g_StartupStageInfo->stageId;
    if ((g_StartupGame.flags & 2u) == 0) {
        if (EbaCreateReplayA(frame->replayMode) == NULL ||
            EbaCreateStage(g_StartupStageInfo->stageArgument) == NULL ||
            GuiStageState::Create() == NULL || EbaCreateBulletMgr() == NULL ||
            EbaCreateLaserMgr() == NULL || CreateStartupOwner42A0A0() == NULL ||
            CreateStartupPauseManager() == NULL || CreateStartupTextManager() == NULL)
            goto failed;
    } else {
        Zc3ReplayStageInit();
        InitializeGuiResources(g_GuiStageState);
        if (EbaCreateStage(g_StartupStageInfo->stageArgument) == NULL)
            goto failed;
    }
    if ((g_StartupGame.flags & 9u) == 0) {
        if (CreateStartupEnemyManager(g_StartupStageInfo->enemyScript) == NULL)
            goto failed;
    } else {
        GtEnemyTimerMgr::ResetTimerAndLists();
    }
    if (CreateStartupOwner412020() == NULL || CreateStartupOwner407700() == NULL ||
        CardInf::Create() == NULL || CsdCreateCardEffectMgr() == NULL)
        goto failed;
    if ((g_StartupGame.flags & 0x20u) == 0) {
        Ow8BgmRestart();
        Ow8PlayBgmFile(0, g_StartupStageInfo->bgmA);
        Ow8PlayBgmFile(1, g_StartupStageInfo->bgmB);
    }
    g_StartupFps->time2C = 0.0;
    g_StartupFps->time24 = 0.0;
    SetUpdateTimerCurrent(&frame->timer, 0);
    while (g_StartupWaitFlag != 0)
        Sleep(16);
    if (g_StartupGame.progress != 0)
        g_StartupGame.stageFrames = 0;
    g_StartupGame.progress = 0;
    g_LoadingScreenState.Finish();
    frame->flags &= ~4u;
    g_StartupGame.flags &= ~0xBu;
    g_FrameLoader.running = 0;
    g_FrameLoader.stopRequested = 1;
    g_StartupInputFlag = 0;
    g_StartupCounterA = 0;
    g_StartupCounterB = 0;
    frame->EnableChains();
    return 0;

failed:
    frame->flags |= 8u;
    if (g_LoadingScreenState.state == 1) {
        g_AnmManager->StopVmById(g_LoadingScreenVmA, 2);
        g_AnmManager->StopVmById(g_LoadingScreenVmB, 2);
        g_AnmManager->StopVmById(g_LoadingScreenVmC, 2);
        g_LoadingScreenState.state = 2;
        g_LoadingScreenVmA.id = 0;
        g_LoadingScreenVmB.id = 0;
        g_LoadingScreenVmC.id = 0;
    }
    if (g_LoadingScreenVisible != 0)
        g_LoadingScreenVisible = 0;
    g_FrameLoader.running = 0;
    g_FrameLoader.stopRequested = 1;
    if (frame->calcElement != NULL)
        frame->calcElement->flags |= 2u;
    if (frame->drawElement != NULL)
        frame->drawElement->flags |= 2u;
    return -1;
}

int GameThreadStartupEntry() {
    return RunGameThreadStartup();
}

} // namespace th128
