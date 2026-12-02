#include "EffectMotionHelpers.hpp"
extern "C" float __stdcall EffectMotionHelpersProbe(CoreMotionState *motion,
    const th128::EffectPoint2 *a, const th128::EffectPoint2 *b)
{
    th128::AdvanceEffectMotion(motion);
    return a->DistanceSquared(b);
}
