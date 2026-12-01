#include "EclVmRun.hpp"
#include "ZunTimer.hpp"

#include <math.h>

// Provider bodies for the generic ECL runner. These are natural C++
// reconstructions; no dependency is replaced with an artificial clobber.
namespace th128 {
namespace {
const double kEclPi = (double)3.1415927410125732421875f;
const double kEclTwoPi = (double)6.283185482025146484375f;

    float __stdcall EaseEclScalar(unsigned int modeIndex, float t)
    {
        switch (modeIndex)
        {
        case 0: return t * t;
        case 3: return 1.0f - (1.0f - t) * (1.0f - t);
        case 1: return t * t * t;
        case 4: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
        case 2: return t * t * t * t;
        case 5: return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t) * (1.0f - t);
        case 8:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * 0.5);
            {
                const double delta = 2.0 - (double)t;
                return (float)((2.0 - delta * delta) * 0.5);
            }
        case 11:
            t += t;
            if (t < 1.0f)
            {
                const double delta = 1.0 - t;
                const double power = delta * delta;
                const double half = 0.5;
                return (float)(half - half * power);
            }
            else
            {
                const double delta = t - 1.0;
                const double power = delta * delta;
                const double half = 0.5;
                return (float)(half + half * power);
            }
        case 9:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * t * 0.5);
            {
                double delta = 2.0 - (double)t;
                delta *= delta;
                delta *= 2.0 - (double)t;
                return (float)((2.0 - delta) * 0.5);
            }
        case 12:
            t += t;
            if (t < 1.0f)
            {
                double delta = 1.0 - t;
                delta *= delta;
                delta *= 1.0 - t;
                const double half = 0.5;
                return (float)(half - half * delta);
            }
            else
            {
                double delta = t - 1.0;
                delta *= delta;
                delta *= t - 1.0;
                const double half = 0.5;
                return (float)(half + half * delta);
            }
        case 10:
            t *= 2.0;
            if (t < 1.0f)
                return (float)((double)t * t * t * t * 0.5);
            {
                double delta = 2.0 - (double)t;
                delta *= delta;
                delta *= 2.0 - (double)t;
                delta *= 2.0 - (double)t;
                return (float)((2.0 - delta) * 0.5);
            }
        case 13:
            t += t;
            if (t < 1.0f)
            {
                double delta = 1.0 - t;
                delta *= delta;
                delta *= 1.0 - t;
                delta *= 1.0 - t;
                const double half = 0.5;
                return (float)(half - half * delta);
            }
            else
            {
                double delta = t - 1.0;
                delta *= delta;
                delta *= t - 1.0;
                delta *= t - 1.0;
                const double half = 0.5;
                return (float)(half + half * delta);
            }
        case 14: return 0.0f;
        case 15: return 1.0f;
        case 6:
        case 7:
            return t;
        }
        return t;
    }

}

__declspec(noinline) float __stdcall EclRunNormalizeAngle(float angle) {
    int corrections = 0;
    while (angle > kEclPi) {
        angle = (float)(angle - kEclTwoPi);
        if (corrections++ > 32)
            break;
    }
    while (angle < -kEclPi) {
        angle = (float)(angle + kEclTwoPi);
        if (corrections++ > 32)
            break;
    }
    return angle;
}

__declspec(noinline) float __stdcall EclRunNormalizeAngleDiff(float target, float current) {
    const double difference = (double)target - (double)current;
    if (kEclPi < difference)
        return (float)((double)target - ((double)current + kEclTwoPi));
    if (kEclPi < (double)current - (double)target)
        return (float)((double)target - ((double)current - kEclTwoPi));
    return (float)difference;
}

// Target 0x00470380 writes X/Y only with FSINCOS. The standard C++ math
// form remains a codegen frontier.
__declspec(noinline) void EclRunVec2::FromAngle(float angle, float radius) {
    x = (float)(cos((double)angle) * (double)radius);
    y = (float)(sin((double)angle) * (double)radius);
}

__declspec(noinline) void EclRunResetInterpTimer(void *owner) {
    EclRunInterp *interp = static_cast<EclRunInterp *>(owner);
    ZunTimer *timer = reinterpret_cast<ZunTimer *>(interp->timer);
    timer->Initialize();
    timer->currentF = 0.0f;
    timer->current = 0;
    timer->previous = -1;
}

__declspec(noinline) float EclRunInterpScalar(EclRunInterp *interp) {
    ZunTimer *timer = reinterpret_cast<ZunTimer *>(interp->timer);
    if (interp->duration > 0) {
        timer->Increment();
        if (timer->current >= interp->duration) {
            const int duration = interp->duration;
            timer->Initialize();
            timer->current = duration;
            timer->previous = duration - 1;
            timer->currentF = (float)duration;
            interp->duration = 0;
            return interp->mode == 7 ? interp->start : interp->goal;
        }
    }

    const unsigned int mode = (unsigned int)interp->mode;
    if (mode == 7) {
        interp->start += interp->goal;
        return interp->start;
    }
    if (mode == 17) {
        interp->start += interp->vel2;
        interp->vel2 += interp->goal;
        return interp->start;
    }

    // The target rounds the timer ratio before evaluating Hermite terms.
    const float t = (float)((double)timer->currentF / (double)interp->duration);
    if (mode == 8) {
        const double u = t;
        const double minusOne = u - 1.0;
        const float goalWeight = (float)(u * u * (3.0 - (u + u)));
        const float startWeight = (float)(minusOne * minusOne * (u + u + 1.0));
        const float startTangent = (float)((1.0 - u) * (1.0 - u) * u);
        const float goalTangent = (float)(minusOne * u * u);
        return goalWeight * interp->goal + startWeight * interp->start +
            startTangent * interp->vel1 + goalTangent * interp->vel2;
    }

    float eased = t;
    const unsigned int modeIndex = mode - 1;
    if (modeIndex <= 15)
        eased = EaseEclScalar(modeIndex, t);
    return (interp->goal - interp->start) * eased + interp->start;
}
}
