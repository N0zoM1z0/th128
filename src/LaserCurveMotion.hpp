#pragma once
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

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
    unsigned char unknown14C[0x598 - 0x14C];
    unsigned int flags;                 // +0x598
};
}
