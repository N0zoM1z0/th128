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
#include "NumericPopupLifecycle.hpp"
#include "BombFactory.hpp"
#include "DebugPoolConstruction.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include <windows.h>

namespace th128 {

// These return types are the reconstructed factory views. Startup only
// observes a null/non-null result, not any of their fields.
struct SgwItemMgr;
struct LaserMgrObject;
struct StartupPauseManager;
SgwItemMgr *CreateItemManager();
LaserMgrObject *CreateLaserManager();
StartupPauseManager *CreateStartupPauseManager();

void FrameThreadState::EnableChains() {
    if (calcElement != NULL)
        calcElement->flags |= 2u;
    if (drawElement != NULL)
        drawElement->flags |= 2u;
}

// Sets the opening power and keeps it inside the configured range.
static __forceinline void SetStartupPower(int power) {
    g_StartupGame.power = power;
    if (g_StartupGame.powerMinimum < g_StartupGame.power)
        g_StartupGame.power = g_StartupGame.powerMinimum;
    else if (g_StartupGame.powerMaximum > g_StartupGame.power)
        g_StartupGame.power = g_StartupGame.powerMaximum;
}

static __forceinline void SetVmFrame2(AnmVm *vm, short frame) {
    if (vm->stopCallback != NULL)
        vm->stopCallback(vm, frame);
    vm->currentFrame = frame;
}

static __forceinline bool CreateStartupManagers()
{
    if ((g_StartupGame.flags & 9u) == 0) {
        if (EmEnemyMgr::Create(g_StartupStageInfo->enemyScript) == NULL)
            return false;
    } else {
        GtEnemyTimerMgr::ResetTimerAndLists();
    }
    return CreateItemManager() != NULL && CreateBombState() != NULL &&
        CardInf::Create() != NULL && CsdCreateCardEffectMgr() != NULL;
}

static __forceinline void RestartLoadingIndicator(AnmVm *&screen, short frame) {
    SetVmFrame2(screen, frame);
    screen->Update();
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
        RestartLoadingIndicator(g_StartupVm, 2);
    }
    g_TimeScale = 1.0f;
    g_StartupGame.elapsedFrames = 0;
    g_StartupGame.stageFrames = 0;
    g_StartupGame.field0AC = 10000;
    if (g_StartupMode != 0) {
        if (g_StartupGame.stage == 16)
            g_StartupGame.rank = 4;
        g_StartupGame.highScore = g_StartupScores[g_StartupGame.route].ranks[g_StartupGame.rank].highScore;
        g_StartupGame.metadata06C = g_StartupScores[g_StartupGame.route].ranks[g_StartupGame.rank].metadata;
        if ((g_StartupGame.flags & 8u) == 0)
            g_StartupGame.metadata068 = 0;
        g_StartupGame.field080 = 0;
        g_StartupGame.score = 0;
        g_StartupGame.bombs = 2;
        if (g_PlayerStageResetGui != NULL)
            CbdUpdateMeterB(g_PlayerStageResetGui, 2, g_StartupGame.bombPieces);
        g_StartupGame.initialPowerMinimum = g_StartupInitialPowerMinimum[g_StartupGame.rank] * 100;
        const int initialMaximum = g_StartupInitialPowerMaximum[g_StartupGame.rank] * 100;
        g_StartupGame.bombPieces = 0;
        g_StartupGame.initialPowerMaximum = initialMaximum;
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
            SetStartupPower(0);
        else if ((g_StartupGame.flags & 8u) == 0)
            SetStartupPower(200);
        else
            SetStartupPower(400);
        g_PlayerStageReset->RebuildOptions();
        g_StartupGame.flags &= ~4u;
        if (frame->replayMode == 0) {
            if (g_StartupScores[g_StartupGame.route].plays < 99999)
                ++g_StartupScores[g_StartupGame.route].plays;
        }
        const unsigned char modeFlags = (unsigned char)g_StartupGame.flags;
        const int initialDelta = (modeFlags & 8u) != 0 ? -512 : 0;
        g_StartupGame.extendIndex = 0;
        g_StartupGame.powerDelta = initialDelta;
    } else {
        int best = g_StartupScores[g_StartupGame.route].ranks[g_StartupGame.rank].highScore;
        g_StartupGame.highScore = g_StartupGame.score;
        if (g_StartupGame.score <= best)
            g_StartupGame.highScore = best;
        if (g_FrameThread->replayMode == 0)
            g_StartupReplay->header->route = g_StartupGame.route;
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
    {
        const void *lastCreated;
        if ((g_StartupGame.flags & 2u) == 0) {
            if (EbaCreateReplayA(frame->replayMode) == NULL ||
                EbaCreateStage(g_StartupStageInfo->stageArgument) == NULL ||
                GuiStageState::Create() == NULL || CreateDebugBulletPool() == NULL ||
                EbaCreateLaserMgr() == NULL || CreateLaserManager() == NULL ||
                CreateStartupPauseManager() == NULL)
                goto failed;
            lastCreated = CreateNumericPopupPanel();
        } else {
            Zc3ReplayStageInit();
            InitializeGuiResources(g_GuiStageState);
            lastCreated = EbaCreateStage(g_StartupStageInfo->stageArgument);
        }
        if (lastCreated == NULL)
            goto failed;
    }
    if (!CreateStartupManagers())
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
    {
        ThreadInf &loader = g_FrameLoader;
        loader.running = 0;
        loader.stopRequested = 1;
    }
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
