#include "EffectMotionHelpers.hpp"
namespace th128 {
float EffectPoint2::DistanceSquared(const EffectPoint2 *other) const
{
    return (x - other->x) * (x - other->x) +
        (y - other->y) * (y - other->y);
}
void __stdcall AdvanceEffectMotion(CoreMotionState *motion)
{
    motion->UpdateVelocity();
    motion->StepPosition();
}
}
