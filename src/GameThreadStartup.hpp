#pragma once

#include "GameThreadFrame.hpp"
#include "LoadingScreenCleanup.hpp"

namespace th128 {

// Partial game-state view rooted at 0x004B4CC0.
struct StartupGameState {
    int highScore;
    int score;
    int power;
    unsigned char unknown00C[0x10];
    int powerThreshold;
    ZunTimer timer;
    unsigned char unknown034[8];
    int lives;
    int lifePieces;
    int bombs;
    int bombPieces;
    int rank;
    unsigned int unknown050;
    int stage;
    unsigned int unknown058;
    int progress;
    int elapsedFrames;
    int stageFrames;
    int metadata068;
    int metadata06C;
    int powerDelta;
    int powerMinimum;
    int powerMaximum;
    int extendIndex;
    int field080;
    int route;
    double startedAt;
    unsigned int flags;
    unsigned char unknown094[8];
    int configuredLives;
    float powerTime;
    int field0A4;
    int field0A8;
    int field0AC;
    int field0B0;
    int initialPowerMinimum;
    int initialPowerMaximum;
};

struct StartupScoreRank {
    unsigned char unknown000[0x18];
    int highScore;
    unsigned char unknown01C;
    signed char metadata;
    unsigned char unknown01E[0x140 - 0x1E];
};

struct StartupScoreRoute {
    StartupScoreRank ranks[5];
    unsigned char unknown640[0x18];
    int plays;
    int activeFrames;
    unsigned char unknown660[0x0C];
};

struct StartupReplayHeader {
    unsigned char unknown000[0x5C];
    int route;
};

struct StartupReplay {
    unsigned char unknown000[0x1C];
    StartupReplayHeader *header;
};

struct StartupStageInfo {
    int stageId;
    int stageArgument;
    const char *enemyScript;
    const char *bgmA;
    const char *bgmB;
};

#pragma pack(push, 4)
struct StartupFps {
    unsigned char unknown000[0x24];
    double time24;
    double time2C;
};
#pragma pack(pop)

typedef char StartupTimerOffset[(offsetof(StartupGameState, timer) == 0x20) ? 1 : -1];
typedef char StartupFlagsOffset[(offsetof(StartupGameState, flags) == 0x90) ? 1 : -1];
typedef char StartupScoreRankSize[(sizeof(StartupScoreRank) == 0x140) ? 1 : -1];
typedef char StartupScoreRouteSize[(sizeof(StartupScoreRoute) == 0x66C) ? 1 : -1];
typedef char StartupFpsTimeOffset[(offsetof(StartupFps, time24) == 0x24) ? 1 : -1];

extern StartupGameState g_StartupGame;
extern StartupScoreRoute *g_StartupScores;
extern StartupReplay *g_StartupReplay;
extern StartupStageInfo *g_StartupStageInfo;
extern StartupFps *g_StartupFps;
extern GlwConfig g_StartupSettings;
extern AnmVm *g_StartupVm;
extern int *g_StartupAnmState;
extern int g_StartupMode;
extern int g_StartupInitialPowerMinimum[];
extern int g_StartupInitialPowerMaximum[];
extern int g_StartupWaitFlag;
extern int g_StartupInputFlag;
extern int g_StartupCounterA;
extern int g_StartupCounterB;

int RunGameThreadStartup();
int GameThreadStartupEntry();
int __fastcall GameThreadStartupDrawCallback(void *frame);

} // namespace th128
