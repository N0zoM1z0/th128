#pragma once

#include "CoreMathHelpers.hpp"
#include "PlayerShotUpdate.hpp"

namespace th128 {

typedef int (__fastcall *ShotStartCallback)(ShotUpdatePlayer *, ShotUpdateShot *, int tick);

struct PlayerShotDefinition {
    signed char interval, phase;
    short damage;
    float offsetX, offsetY;
    float width, height;
    float angle, speed;
    signed char optionIndex, kind;
    short scriptIndex;
    short unknown020, soundId;
    ShotStartCallback onStart;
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
    unsigned char unknown05C[4];
    int damage;
    unsigned char unknown064[4];
    float width, height;
    unsigned char unknown070[4];
    const PlayerShotDefinition *definition;

    int Tick();
};

static_assert(sizeof(PlayerShotDefinition) == 0x34 &&
    offsetof(PlayerShotDefinition, kind) == 0x1D &&
    offsetof(PlayerShotDefinition, onStart) == 0x24 &&
    offsetof(PlayerShotDefinition, update) == 0x28, "shot definition fields");
static_assert(sizeof(PlayerShotSlot) == 0x78 &&
    offsetof(PlayerShotSlot, motion) == 0x14 &&
    offsetof(PlayerShotSlot, damage) == 0x60 &&
    offsetof(PlayerShotSlot, width) == 0x68 &&
    offsetof(PlayerShotSlot, definition) == 0x74, "player shot pool stride");

} // namespace th128
