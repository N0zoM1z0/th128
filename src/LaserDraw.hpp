#pragma once
#include <stddef.h>
#include "AngleMath.hpp"
#include "AnmVm.hpp"
#include "AnmManager.hpp"

namespace th128 {
// The position type whose polar setter is the out-of-line FSINCOS at
// 0x00410D80 (defined with the card effect update).
struct FreezeSweepPoint : ZunVec3 {
    void SetPolar(float angle, float distance);
};

// Draw view of LaserLineInf (vtable 0x004A2C1C slot 5).
struct LaserLineDraw
{
    virtual int Draw();                 // 0x0042C050

    unsigned char unknown004[0x50 - 4];
    ZunVec3 position;                   // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                        // +0x68
    float length;                       // +0x6C
    unsigned char unknown070[0x78 - 0x70];
    float startOffset;                  // +0x78
    unsigned char unknown07C[0x914 - 0x7C];
    AnmVm vms[3];                       // body, origin marker, tip marker
};
}
