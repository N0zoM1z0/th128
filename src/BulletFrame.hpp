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
    unsigned int unknownA2C;
    BulletFrameOwner *nextInLayer;                    // +A30
    unsigned int unknownA34;
    int exSound;                                     // +A38
    unsigned int unknownA3C;
    int layer;                                       // +A40
    unsigned char unknownA44[0xD5C - 0xA44];
    ZunTimer initialSpeedTimer;                       // +D5C
    unsigned char unknownD70[0xDEC - 0xD70];
    ZunTimer angularTimer;                            // +DEC
    float angularAcceleration, angularVelocity;       // +E00, +E04
    unsigned char unknownE08[0x18];
    int angularDuration;                              // +E20
    unsigned char unknownE24[0xE74 - 0xE24];
    int exMode;                                      // +E74
    unsigned char unknownE78[0x18];
    float bounceSpeed;                               // +E90
    unsigned char unknownE94[0x1C];
    int bounceCount, bounceLimit;                     // +EB0, +EB4
    unsigned int bounceMask;                         // +EB8
    unsigned char unknownEBC[8];
    ZunTimer timeout;                                // +EC4
    unsigned char unknownED8[0x1154 - 0xED8];
    AnmVmScalarTransition scaleTransition;            // +1154
    float scale;
    ZunTimer age, lifetime;                          // +1184, +1198
    unsigned char unknown11AC[0x0C];

    int Update();                                   // 0x00408640
    void ProcessExInstructions();                    // 0x00409A90; unjoined
    int StepExFlag1();                               // 0x0040AB10
    int StepExFlag8();                               // 0x0040ADF0
    int StepExMode0();                               // 0x0040AE90; unjoined
    int StepExMode1();                               // 0x0040B050; unjoined
    int StepExMode2();                               // 0x0040B200; unjoined
    int ReflectBottomWall();                         // 0x0040B4F0
    int StepExFlag40();                              // 0x0040B550
    int StepExFlag20000();                           // 0x0040B7D0; unjoined
    int StepExFlag100();                             // 0x0040BA40; unjoined
};
typedef char BulletFrameShadowOffset[(offsetof(BulletFrameOwner, shadow) == 0x4F0) ? 1 : -1];
typedef char BulletFramePositionOffset[(offsetof(BulletFrameOwner, position) == 0x9D8) ? 1 : -1];
typedef char BulletFrameStateOffset[(offsetof(BulletFrameOwner, state) == 0xA2A) ? 1 : -1];
typedef char BulletFrameNextOffset[(offsetof(BulletFrameOwner, nextInLayer) == 0xA30) ? 1 : -1];
typedef char BulletFrameLayerOffset[(offsetof(BulletFrameOwner, layer) == 0xA40) ? 1 : -1];
typedef char BulletInitialSpeedTimerOffset[(offsetof(BulletFrameOwner, initialSpeedTimer) == 0xD5C) ? 1 : -1];
typedef char BulletAngularTimerOffset[(offsetof(BulletFrameOwner, angularTimer) == 0xDEC) ? 1 : -1];
typedef char BulletAngularAccelerationOffset[(offsetof(BulletFrameOwner, angularAcceleration) == 0xE00) ? 1 : -1];
typedef char BulletAngularDurationOffset[(offsetof(BulletFrameOwner, angularDuration) == 0xE20) ? 1 : -1];
typedef char BulletExSoundOffset[(offsetof(BulletFrameOwner, exSound) == 0xA38) ? 1 : -1];
typedef char BulletBounceSpeedOffset[(offsetof(BulletFrameOwner, bounceSpeed) == 0xE90) ? 1 : -1];
typedef char BulletBounceCountOffset[(offsetof(BulletFrameOwner, bounceCount) == 0xEB0) ? 1 : -1];
typedef char BulletBounceMaskOffset[(offsetof(BulletFrameOwner, bounceMask) == 0xEB8) ? 1 : -1];
typedef char BulletFrameModeOffset[(offsetof(BulletFrameOwner, exMode) == 0xE74) ? 1 : -1];
typedef char BulletFrameScaleOffset[(offsetof(BulletFrameOwner, scaleTransition) == 0x1154) ? 1 : -1];
typedef char BulletFrameAgeOffset[(offsetof(BulletFrameOwner, age) == 0x1184) ? 1 : -1];
typedef char BulletFrameLifetimeOffset[(offsetof(BulletFrameOwner, lifetime) == 0x1198) ? 1 : -1];
}
