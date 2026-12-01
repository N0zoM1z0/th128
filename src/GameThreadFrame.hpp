#pragma once

#include "Chain.hpp"
#include "ZunTimer.hpp"
#include "ThreadInf.hpp"
#include "AnmManager.hpp"
#include "EffectBitmapHelpers.hpp"
#include "SceneFlash.hpp"
#include "GuiLaserWave.hpp"
#include <stddef.h>

namespace th128 {

struct FrameThreadSettings : GlwConfig {
    FrameThreadSettings() { ResetDefaults(); }
};

struct FrameThreadState {
    unsigned int lifecycleFlags;
    unsigned int unknown004;
    ChainElem *calcElement;
    ChainElem *drawElement;
    ZunTimer timer;
    FrameThreadSettings settings;
    unsigned int flags;
    unsigned char unknown064[0x10];
    int replayMode;

    FrameThreadState();
};

typedef char FrameThreadStateSize[(sizeof(FrameThreadState) == 0x78) ? 1 : -1];
typedef char FrameThreadSettingsOffset[(offsetof(FrameThreadState, settings) == 0x24) ? 1 : -1];

struct FrameChainOwner {
    unsigned char unknown000[8];
    ChainElem *calcElement;
    ChainElem *drawElement;
};

struct FrameGuiState {
    unsigned char unknown000[0x5888];
    AnmId primaryLabel;
    unsigned char unknown588C[0x178];
    unsigned int flags;
    ZunTimer bonusTimer;
};

struct FrameGameState {
    unsigned char unknown000[0x60];
    int elapsedFrames;
    int stageFrames;
    unsigned char unknown068[0x1C];
    int route;
    double startedAt;
    unsigned int flags;
};

struct FrameReplayState {
    unsigned char unknown000[0x10];
    int mode;
};

struct FrameScoreRecord {
    unsigned char unknown000[0x65C];
    int activeFrames;
    unsigned char unknown660[0x0C];
};

struct FrameBgmState {
    unsigned char unknown000[0x1C];
    int trackIndex;
};

struct FrameAsciiState {
    unsigned char unknown000[0x1C898];
    AnmId stageVm;
};

extern FrameThreadState *g_FrameThread;
extern FrameGuiState *g_FrameGui;
extern FrameGameState g_FrameGame;
extern FrameReplayState *g_FrameReplay;
extern FrameScoreRecord *g_FrameScoreRecords;
extern FrameBgmState *g_FrameBgm;
extern FrameAsciiState *g_FrameAscii;
extern FrameChainOwner *g_FramePlayer;
extern FrameChainOwner *g_FrameBullets;
extern FrameChainOwner *g_FrameEnemies;
extern FrameChainOwner *g_FrameItems;
extern FrameChainOwner *g_FrameLasers;
extern FrameChainOwner *g_FrameOwner4B8940;
extern FrameChainOwner *g_FrameOwner4B892C;
extern FrameChainOwner *g_FrameOwner4B8A90;
extern FrameChainOwner *g_FrameOwner4B8938;
extern ThreadInf g_FrameLoader;
extern EffMode558 g_FrameEffectMode;
extern unsigned int g_FrameSessionFlags;
extern unsigned int g_FramePressedButtons;
extern int g_FrameNextScene;
extern int g_FrameStageReady;

void StartFrameStageBackground();
void ResetFramePlayerState();
void __stdcall ClearFrameEnemies(FrameChainOwner *manager);
void PrepareFrameReplay();
void RebuildFrameGui();
void RebuildFramePlayer();
void __stdcall ShutdownFrameTransition(SceneFlashOwner *transition);
int __stdcall RunGameThreadFrame(FrameThreadState *frame);
int __fastcall GameThreadFrameCallback(void *frame);

} // namespace th128
