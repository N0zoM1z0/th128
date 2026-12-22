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
struct PlayerShotDefinition;
struct ShotUpdateTarget;
struct ShotUpdateShot {
    ZunTimer timer;              // +0x00, current at +0x04
    ZunVec3 position;            // +0x14
    ZunVec3 velocity;            // +0x20
    float speed;                 // +0x2C
    float angle;                 // +0x30
    unsigned char unknown34[0x48 - 0x34];
    int state;                   // +0x48, 2 = retiring
    AnmId vm;                    // +0x4C
    AnmId secondaryVm;           // +0x50
    ShotUpdateTarget *target;    // +0x54
    int field58;                 // +0x58
    int field5C;                 // +0x5C
    unsigned char unknown60[4];
    int targetId;                // +0x64
    unsigned char unknown68[4];
    float length;                // +0x6C
    float storedAngle;           // +0x70
    const PlayerShotDefinition *definition; // +0x74
};
int __fastcall UpdateHomingAmuletShot(ShotUpdatePlayer *, ShotUpdateShot *shot);  // 0x0043FFC0
int __fastcall UpdateOptionBeamShot(ShotUpdatePlayer *, ShotUpdateShot *shot);    // 0x00440210
int __fastcall UpdateSeekingShot(ShotUpdatePlayer *, ShotUpdateShot *shot);       // 0x00440370
int __fastcall UpdateDeceleratingShot(ShotUpdatePlayer *, ShotUpdateShot *shot);  // 0x00440580
int __fastcall UpdateFallingShot(ShotUpdatePlayer *, ShotUpdateShot *shot);       // 0x00440690
typedef int (__fastcall *ShotUpdateCallback)(ShotUpdatePlayer *, ShotUpdateShot *);
}
