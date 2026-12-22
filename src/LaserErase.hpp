#pragma once
#include "EnemyDeath.hpp"
#include "ZunMath.hpp"

namespace th128 {
// Vtable slot 7 of the laser kinds: remove the whole laser, leaving a cancel
// effect every 16 pixels. Offsets are target observations.
struct LaserEraseView
{
    virtual int Erase(int unused, int skipProtected);   // slot 7

    unsigned char unknown004[0x0C - 4];
    int state;                          // +0x0C
    unsigned char unknown010[0x50 - 0x10];
    ZunVec3 position;                   // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                        // +0x68
    float length;                       // +0x6C
    unsigned char unknown070[0x5B4 - 0x70];
    int protection;                     // +0x5B4
};

struct LaserLineErase : LaserEraseView
{
    virtual int Erase(int unused, int skipProtected);   // 0x0042D310
    unsigned char unknown5B8[0x5E8 - 0x5B8];
    int color;                          // +0x5E8
};

struct LaserInfiniteErase : LaserEraseView
{
    virtual int Erase(int unused, int skipProtected);   // 0x0042EC00
    unsigned char unknown5B8[0x614 - 0x5B8];
    int color;                          // +0x614
};

// One stored sample of a curve laser.
struct LaserCurveSample
{
    ZunVec3 position;
    unsigned char unknown0C[0x20 - 0x0C];
};

struct LaserCurveErase : LaserEraseView
{
    virtual int Erase(int unused, int skipProtected);   // 0x00431DA0
    unsigned char unknown5B8[0x5DC - 0x5B8];
    int color;                          // +0x5DC
    int sampleCount;                    // +0x5E0
    unsigned char unknown5E4[0x12E4 - 0x5E4];
    LaserCurveSample *samples;          // +0x12E4
};

// The laser manager owns the bullet animation resource used by the effects.
struct LaserEffectOwner
{
    unsigned char unknown000[0x5F4];
    EnemyWorldAnimationResource *animations;
};
}
extern th128::LaserEffectOwner *g_LaserEffectOwner;     // 0x004B8A60
