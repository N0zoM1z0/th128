#include "OpusWave18.hpp"

namespace th128 {

void Ow18TimerRewind(ZunTimer *timer, int amount) {
    timer->Add((float)-amount);
}

int Ow18FadeLaser::TickFade() {
    fadeTimer.Add(-1.0f);
    if (fadeTimer.current <= 0) {
        flags ^= 0x100;
        return 1;
    }
    return 0;
}

int Ow18MovingLaser::MoveStepA() {
    if (timer.current >= duration) {
        flags &= ~4U;
        return 1;
    }
    angle += angularVelocity * g_TimeScale;
    ZunVec3 delta;
    delta.x = acceleration.x * g_TimeScale;
    delta.y = acceleration.y * g_TimeScale;
    delta.z = acceleration.z * g_TimeScale;
    velocity += delta;
    if (fabsf(velocity.x) > (double)0.0001f || fabsf(velocity.y) > (double)0.0001f) {
        heading = atan2f(velocity.y, velocity.x);
    }
    timer.Increment();
    return 0;
}

int Ow18MovingLaserB::MoveStepB() {
    if (timer.current >= duration) {
        flags &= ~4U;
        return 1;
    }
    angle += angularVelocity * g_TimeScale;
    ZunVec3 delta;
    delta.x = acceleration.x * g_TimeScale;
    delta.y = acceleration.y * g_TimeScale;
    delta.z = acceleration.z * g_TimeScale;
    velocity += delta;
    if (fabsf(velocity.x) > (double)0.0001f || fabsf(velocity.y) > (double)0.0001f) {
        heading = atan2f(velocity.y, velocity.x);
    }
    timer.Increment();
    return 0;
}

int Ow18Bullet::AccelStep() {
    if (accelTimer.current >= accelDuration) {
        flags &= ~4U;
        return 1;
    }
    speed += accelSpeed * g_TimeScale;
    ZunVec3 delta;
    delta.x = acceleration.x * g_TimeScale;
    delta.y = acceleration.y * g_TimeScale;
    delta.z = acceleration.z * g_TimeScale;
    Ow18Vec3Add(&velocity, &velocity, &delta);
    if (fabsf(velocity.x) > (double)0.0001f || fabsf(velocity.y) > (double)0.0001f) {
        heading = atan2f(velocity.y, velocity.x);
        speed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
    }
    accelTimer.Increment();
    return 0;
}

int Ow18Bullet::AccelStepEx() {
    if (exTimer.current >= exDuration) {
        flags &= ~0x200000U;
        return 1;
    }
    speed += exSpeed * g_TimeScale;
    ZunVec3 delta;
    delta.x = exAcceleration.x * g_TimeScale;
    delta.y = exAcceleration.y * g_TimeScale;
    delta.z = exAcceleration.z * g_TimeScale;
    velocity += delta;
    if (fabsf(velocity.x) > (double)0.0001f || fabsf(velocity.y) > (double)0.0001f) {
        heading = atan2f(velocity.y, velocity.x);
    }
    exTimer.Increment();
    return 0;
}

} // namespace th128
