#pragma once
#include "AnmManager.hpp"
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

namespace th128 {
// JP v1.00a player-shot update callbacks from the definition table at
// 0x004B1A18. Each receives the shot in EDX (__fastcall second argument);
// the first argument is unused. Offsets are target observations; names are
// reconstruction hypotheses.
struct ShotUpdatePlayer;
struct ShotUpdateShot {
    ZunTimer timer;              // +0x00, current at +0x04
    ZunVec3 position;            // +0x14
    unsigned char unknown20[0x2C - 0x20];
    float speed;                 // +0x2C
    float angle;                 // +0x30
    unsigned char unknown34[0x48 - 0x34];
    int state;                   // +0x48, 2 = retiring
    AnmId vm;                    // +0x4C
};
int __fastcall UpdateDeceleratingShot(ShotUpdatePlayer *, ShotUpdateShot *shot);
typedef int (__fastcall *ShotUpdateCallback)(ShotUpdatePlayer *, ShotUpdateShot *);
}
