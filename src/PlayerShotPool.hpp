#pragma once

#include "CoreMathHelpers.hpp"
#include "PlayerShotUpdate.hpp"

namespace th128 {

struct PlayerShotDefinition {
    unsigned char unknown000[0x1D];
    signed char kind;
    unsigned char unknown01E[0x28 - 0x1E];
    ShotUpdateCallback update;
    unsigned char unknown02C[0x34 - 0x2C];
};

struct PlayerShotSlot {
    ZunTimer age;
    CoreMotionState motion;
    int state;
    AnmId primaryVm, secondaryVm;
    unsigned char unknown054[4];
    int field058;
    unsigned char unknown05C[0x74 - 0x5C];
    const PlayerShotDefinition *definition;
};

static_assert(sizeof(PlayerShotDefinition) == 0x34 &&
    offsetof(PlayerShotDefinition, update) == 0x28, "shot definition fields");
static_assert(sizeof(PlayerShotSlot) == 0x78 &&
    offsetof(PlayerShotSlot, motion) == 0x14 &&
    offsetof(PlayerShotSlot, definition) == 0x74, "player shot pool stride");

} // namespace th128
