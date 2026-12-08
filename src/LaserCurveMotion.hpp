#pragma once
#include "ZunMath.hpp"
#include "ZunTimer.hpp"
#include "AnmVm.hpp"

namespace th128 {
// Motion view of LaserCurveInf (vtable 0x004A2C84); slot 15 is the timed
// angular acceleration step. Offsets are target observations.
struct LaserCurveMotion
{
    virtual int AngularStep();          // slot 15, 0x00431210

    unsigned char unknown004[0x5C - 4];
    ZunVec3 velocity;                   // +0x5C
    float heading;                      // +0x68
    unsigned char unknown06C[0x74 - 0x6C];
    float speed;                        // +0x74
    unsigned char unknown078[0x114 - 0x78];
    ZunTimer angularTimer;              // +0x114
    float acceleration;                 // +0x128
    float angularVelocity;              // +0x12C
    unsigned char unknown130[0x148 - 0x130];
    int angularDuration;                // +0x148
    unsigned char unknown14C[0x15C - 0x14C];
    ZunTimer burstTimer;                // +0x15C
    float burstSpeed;                   // +0x170
    float burstTurn;                    // +0x174
    unsigned char unknown178[0x190 - 0x178];
    int burstInterval;                  // +0x190
    int burstLimit;                     // +0x194
    int burstCount;                     // +0x198
    unsigned char unknown19C[0x598 - 0x19C];
    unsigned int flags;                 // +0x598
};

// Line and curve lasers share the timed burst step in vtable slot 16; only
// the burst sound slot differs between the two layouts.
struct LaserLineBurst : LaserCurveMotion
{
    unsigned char unknown59C[0x910 - 0x59C];
    int burstSound;                     // +0x910
    virtual int BurstStep();            // 0x0042B8A0
};
struct LaserCurveBurst : LaserCurveMotion
{
    unsigned char unknown59C[0x908 - 0x59C];
    int burstSound;                     // +0x908
    virtual int BurstStep();            // 0x00431090
};

// Draw view of LaserInfiniteInf (vtable 0x004A2CEC slot 5).
struct LaserInfiniteDraw
{
    virtual int Draw();                 // 0x0042DAD0

    unsigned char unknown004[0x50 - 4];
    ZunVec3 position;                   // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                        // +0x68
    unsigned char unknown06C[0x78 - 0x6C];
    float startOffset;                  // +0x78
    unsigned char unknown07C[0x938 - 0x7C];
    AnmVm vms[2];                       // +0x938 body, +0xE20 origin marker
};
}
