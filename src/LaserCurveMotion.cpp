#include "LaserCurveMotion.hpp"
#include "AngleMath.hpp"
#include "SoundManager.hpp"
#include "AnmManager.hpp"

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

namespace {
__forceinline void ResetBurstTimer(ZunTimer &timer)
{
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}

__forceinline void AdvanceBurstTimer(ZunTimer &timer)
{
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f) {
        ++timer.current;
        timer.currentF = (float)((double)timer.currentF + 1.0);
    } else {
        timer.currentF = *timer.gameSpeed + timer.currentF;
        timer.current = (int)timer.currentF;
    }
}

// Fire one burst when the interval elapses; otherwise slow down toward it.
template <class Laser>
__forceinline int StepBurst(Laser *laser)
{
    int interval = laser->burstInterval;
    float speed;
    if (laser->burstTimer.current >= interval) {
        if (laser->burstSound >= 0)
            g_SoundManager.PlaySfx(laser->burstSound);
        ++laser->burstCount;
        laser->heading += laser->burstTurn;
        speed = laser->speed = laser->burstSpeed;
        ResetBurstTimer(laser->burstTimer);
        if (laser->burstCount >= laser->burstLimit) {
            laser->velocity.SetPolarXY(laser->heading, speed);
            laser->flags &= ~0x10U;
            return 1;
        }
    } else {
        speed = laser->speed - laser->burstTimer.currentF * laser->speed / interval;
    }
    laser->velocity.SetPolarXY(laser->heading, speed);
    AdvanceBurstTimer(laser->burstTimer);
    return 0;
}
}

int LaserLineBurst::BurstStep()
{
    return StepBurst(this);
}

int LaserCurveBurst::BurstStep()
{
    return StepBurst(this);
}

typedef char LaserInfiniteDrawVms[(offsetof(LaserInfiniteDraw, vms) == 0x938) ? 1 : -1];

int LaserInfiniteDraw::Draw()
{
    AnmVm *body = &vms[0];
    body->secondaryPosition.x = position.x + 128.0 + 192.0;
    body->secondaryPosition.y = position.y + 16.0;
    body->secondaryPosition.z = position.z;
    body->unknown02C = AddAngles(angle, 1.5707964f);
    body->flags |= 4;
    body->Draw(g_AnmManager);
    if (startOffset == 0.0f) {
        vms[1].secondaryPosition.x = position.x + 128.0 + 192.0;
        vms[1].secondaryPosition.y = position.y + 16.0;
        vms[1].secondaryPosition.z = position.z;
        vms[1].Draw(g_AnmManager);
    }
    return 0;
}
}
