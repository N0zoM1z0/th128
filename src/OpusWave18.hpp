#pragma once

#include <math.h>
#include "ZunTimer.hpp"
#include "ZunMath.hpp"

namespace th128 {

// ---- 0x00432B10: rewind a timer by an integer amount ----
void Ow18TimerRewind(ZunTimer *timer, int amount);

// ---- 0x00431390: laser fade countdown ----
struct Ow18FadeLaser {
    unsigned char pad000[0x39C];
    ZunTimer fadeTimer;      // +0x39C
    unsigned char pad3B0[0x598 - 0x3B0];
    unsigned int flags;      // +0x598

    int TickFade();
};

// ---- 0x0042BA20 / 0x004312A0: accelerated laser motion step ----
struct Ow18MovingLaser {
    unsigned char pad000[0x5C];
    ZunVec3 velocity;        // +0x5C
    float heading;           // +0x68
    unsigned char pad06C[0x74 - 0x6C];
    float angle;             // +0x74
    unsigned char pad078[0xCC - 0x78];
    ZunTimer timer;          // +0xCC
    float angularVelocity;   // +0xE0
    unsigned char pad0E4[0xF4 - 0xE4];
    ZunVec3 acceleration;    // +0xF4
    int duration;            // +0x100
    unsigned char pad104[0x598 - 0x104];
    unsigned int flags;      // +0x598

    int MoveStepA();
};
struct Ow18MovingLaserB : Ow18MovingLaser {
    int MoveStepB();
};

// D3DXVec3Add-style helper (separate output and input pointers).
inline ZunVec3 *Ow18Vec3Add(ZunVec3 *out, const ZunVec3 *a, const ZunVec3 *b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}

// ---- 0x0040ACD0 / 0x0040AB90: accelerated bullet motion steps ----
struct Ow18Bullet {
    unsigned char pad0000[0x9E4];
    ZunVec3 velocity;        // +0x9E4
    float speed;             // +0x9F0
    float heading;           // +0x9F4
    unsigned char pad09F8[0xA20 - 0x9F8];
    unsigned int flags;      // +0xA20
    unsigned char pad0A24[0xDA4 - 0xA24];
    ZunTimer accelTimer;     // +0xDA4
    float accelSpeed;        // +0xDB8
    unsigned char pad0DBC[0xDCC - 0xDBC];
    ZunVec3 acceleration;    // +0xDCC
    int accelDuration;       // +0xDD8
    unsigned char pad0DDC[0x102C - 0xDDC];
    ZunTimer exTimer;        // +0x102C
    float exSpeed;           // +0x1040
    unsigned char pad1044[0x1054 - 0x1044];
    ZunVec3 exAcceleration;  // +0x1054
    int exDuration;          // +0x1060

    int AccelStep();
    int AccelStepEx();
};

} // namespace th128
