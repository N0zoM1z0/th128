#pragma once

#include "AnmVm.hpp"
#include "CoreMathHelpers.hpp"
#include "InterpBatch1.hpp"

namespace th128 {
// Partial bullet view from the complete 1804B frame owner. Allocation and
// original class identity remain separate questions.
struct BulletFrameOwner {
    unsigned int flags;
    int cooldown;
    AnmVm animation, shadow;                         // +008, +4F0
    ZunVec3 position, velocity;                      // +9D8, +9E4
    float speed, heading;
    IbVec2 hitbox;                                   // +9F8
    unsigned char unknownA00[0x18];
    int boundsGrace, cancelScript;                    // +A18, +A1C
    unsigned int exFlags;                            // +A20
    unsigned char unknownA24[6];
    unsigned short state;                            // +A2A
    unsigned char unknownA2C[0xE74 - 0xA2C];
    int exMode;                                      // +E74
    unsigned char unknownE78[0xEC4 - 0xE78];
    ZunTimer timeout;                                // +EC4
    unsigned char unknownED8[0x1154 - 0xED8];
    AnmVmScalarTransition scaleTransition;            // +1154
    float scale;
    ZunTimer age, lifetime;                          // +1184, +1198
    unsigned char unknown11AC[0x0C];

    int Update();                                   // 0x00408640
    void ProcessExInstructions();                    // 0x00409A90; unjoined
    int StepExFlag1();                               // 0x0040AB10; unjoined
    int StepExFlag8();                               // 0x0040ADF0; unjoined
    int StepExMode0();                               // 0x0040AE90; unjoined
    int StepExMode1();                               // 0x0040B050; unjoined
    int StepExMode2();                               // 0x0040B200; unjoined
    int StepExFlag40();                              // 0x0040B550; unjoined
    int StepExFlag20000();                           // 0x0040B7D0; unjoined
    int StepExFlag100();                             // 0x0040BA40; unjoined
};
typedef char BulletFrameShadowOffset[(offsetof(BulletFrameOwner, shadow) == 0x4F0) ? 1 : -1];
typedef char BulletFramePositionOffset[(offsetof(BulletFrameOwner, position) == 0x9D8) ? 1 : -1];
typedef char BulletFrameStateOffset[(offsetof(BulletFrameOwner, state) == 0xA2A) ? 1 : -1];
typedef char BulletFrameModeOffset[(offsetof(BulletFrameOwner, exMode) == 0xE74) ? 1 : -1];
typedef char BulletFrameScaleOffset[(offsetof(BulletFrameOwner, scaleTransition) == 0x1154) ? 1 : -1];
typedef char BulletFrameAgeOffset[(offsetof(BulletFrameOwner, age) == 0x1184) ? 1 : -1];
typedef char BulletFrameLifetimeOffset[(offsetof(BulletFrameOwner, lifetime) == 0x1198) ? 1 : -1];
}
