#pragma once

#include "ZunMath.hpp"

namespace th128 {
// How far a ray from origin along angle travels before a blocker stops it;
// 99999 when nothing is in the way.
float __stdcall LaserBeamObjectLimit(const ZunVec3 *origin, float angle);   // 0x0040FD00
float __stdcall LaserBeamEnemyLimit(const ZunVec3 *origin, float angle);    // 0x0041E290
}
