#pragma once
#include "CoreMathHelpers.hpp"
namespace th128 {
struct EffectPoint2 {
    float x, y;
    float DistanceSquared(const EffectPoint2 *other) const;
};
void __stdcall AdvanceEffectMotion(CoreMotionState *motion);
}
