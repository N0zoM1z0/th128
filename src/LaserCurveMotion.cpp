#include "LaserCurveMotion.hpp"
#include "AngleMath.hpp"

#include <stddef.h>

namespace th128 {
typedef char LaserCurveMotionTimer[(offsetof(LaserCurveMotion, angularTimer) == 0x114) ? 1 : -1];
typedef char LaserCurveMotionFlags[(offsetof(LaserCurveMotion, flags) == 0x598) ? 1 : -1];

int LaserCurveMotion::AngularStep()
{
    if (angularTimer.current >= angularDuration) {
        flags &= ~8U;
        return 1;
    }
    heading = AddAngles(heading, angularVelocity * g_TimeScale);
    speed += acceleration * g_TimeScale;
    velocity.SetPolarXY(heading, speed);
    angularTimer.Increment();
    return 0;
}
}
