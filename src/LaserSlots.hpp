#pragma once
#include "LaserData.hpp"
#include "ZunTimer.hpp"

namespace th128 {
// Collision view shared by the line, curve and infinite lasers. Offsets are
// target observations; each kind overrides the same virtual slot positions.
struct LaserHitView
{
    virtual int Touches(const ZunVec3 *center, float radius);   // slot 12

    unsigned char unknown004[0x50 - 4];
    ZunVec3 position;                   // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                        // +0x68
    float length;                       // +0x6C
    float width;                        // +0x70
};

struct LaserLineTouch : LaserHitView
{
    virtual int Touches(const ZunVec3 *center, float radius);   // 0x0042D430
};
struct LaserCurveTouch : LaserHitView
{
    virtual int Touches(const ZunVec3 *center, float radius);   // 0x00431EF0
};
struct LaserInfiniteTouch : LaserHitView
{
    virtual int Touches(const ZunVec3 *center, float radius);   // 0x0042ED90
};
}
