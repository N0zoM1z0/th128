#include "BulletFrame.hpp"
#include "AngleMath.hpp"
namespace th128 {
// Logical interface of the unjoined XY-only polar clone at 0x0040D110.
struct BulletPolarVelocity {
    float x, y;
    void SetPolar(float angle, float radius);
};
int BulletFrameOwner::StepExFlag1() {
    if (initialSpeedTimer.current > 16) {
        exFlags ^= 1U;
        return 1;
    }
    const float extra = (float)(5.0 - (double)initialSpeedTimer.currentF * 5.0 * 0.0625);
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, speed + extra);
    initialSpeedTimer.Increment();
    return 0;
}
int BulletFrameOwner::StepExFlag8() {
    if (angularTimer.current >= angularDuration) {
        exFlags &= ~8U;
        return 1;
    }
    heading = AddAngles(heading, angularVelocity * g_TimeScale);
    speed += angularAcceleration * g_TimeScale;
    reinterpret_cast<BulletPolarVelocity *>(&velocity)->SetPolar(heading, speed);
    angularTimer.Increment();
    return 0;
}
}
