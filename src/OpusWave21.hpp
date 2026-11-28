#pragma once

#include "AnmManager.hpp"
#include "ZunTimer.hpp"

namespace th128 {

struct Ow21GameplayState {
    unsigned char pad00[0x74];
    int isReplay; // +0x74
};
extern Ow21GameplayState *g_Ow21Gameplay; // 0x004B8954
extern double g_Ow21ResumeTime;           // 0x004B4D48
extern float g_Ow21TimeScale;             // 0x004B6F58
double Ow21GetElapsedSeconds();           // 0x00455160

// ---- 0x004382D0 / 0x004391E0: leave the pause menu into a new state ----
struct Ow21PauseMenu {
    unsigned char pad000[4];
    int state;              // +0x004
    unsigned char pad008[0x10 - 0x08];
    ZunTimer stateTimer;    // +0x010
    unsigned char pad024[0x1E8 - 0x24];
    AnmId cursorVm;         // +0x1E8
    AnmId menuVm;           // +0x1EC
    unsigned char pad1F0[0x2D8 - 0x1F0];
    float savedTimeScale;   // +0x2D8

    void LeaveTo15();
    void LeaveTo1C();
};

} // namespace th128
