#pragma once

#include "AnmManager.hpp"
#include "MenuCursor.hpp"
#include "ReplayFile.hpp"
#include "ReplayManagerLifetime.hpp"
#include "ZunTimer.hpp"

namespace th128 {
struct PauseMenuUpdate {
    unsigned char unknown000[4];
    int state;
    unsigned char unknown008[8];
    ZunTimer stateTimer;                    // +0x010
    ZunTimer secondaryTimer;                // +0x024
    MenuCursor cursor;                      // +0x038
    MenuCursor nameCursor;                  // +0x110
    AnmId menuVm;                           // +0x1E8
    AnmId backgroundVm;                     // +0x1EC
    int nameLength;                         // +0x1F0
    int replayClearEligible;                // +0x1F4
    unsigned char unknown1F8[4];
    int isGameOver;                         // +0x1FC
    int savedInputMode;                     // +0x200
    ReplayManagerView *replaySlots[25];     // +0x204
    unsigned char unknown268[0x2CC - 0x268];
    ReplayPlayerName replayName;            // +0x2CC, eight characters and NUL
    unsigned char unknown2D5[3];
    float savedTimeScale;                   // +0x2D8

    void Tick();                            // 0x00437230
};

static_assert(offsetof(PauseMenuUpdate, stateTimer) == 0x10, "pause state timer");
static_assert(offsetof(PauseMenuUpdate, cursor) == 0x38, "pause menu cursor");
static_assert(offsetof(PauseMenuUpdate, nameCursor) == 0x110, "pause name cursor");
static_assert(offsetof(PauseMenuUpdate, menuVm) == 0x1E8, "pause menu VM");
static_assert(offsetof(PauseMenuUpdate, replaySlots) == 0x204, "pause replay slots");
static_assert(offsetof(PauseMenuUpdate, replayName) == 0x2CC, "pause replay name");
static_assert(offsetof(PauseMenuUpdate, savedTimeScale) == 0x2D8, "pause time scale");
} // namespace th128