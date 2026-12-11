#include "EclVmRun.hpp"
#include "ZunTimer.hpp"
#include "EnemyMgrMathHelpers.hpp"

#include <math.h>

// Provider bodies for the generic ECL runner. These are natural C++
// reconstructions; no dependency is replaced with an artificial clobber.
namespace th128 {
namespace {
const double kEclPi = (double)3.1415927410125732421875f;
const double kEclTwoPi = (double)6.283185482025146484375f;

inline EmVec2 AddFramePair(const EmVec2 &left, const EmVec2 &right) {
    EmVec2 result = { left.x + right.x, left.y + right.y };
    return result;
}

inline EmVec2 ScaleFramePair(const EmVec2 &value, float weight) {
    EmVec2 result = { value.x * weight, value.y * weight };
    return result;
}

    float __stdcall EaseEclScalar(unsigned int modeIndex, float t)
    {
        // Both callers check the index before entering the easing table.
        __assume(modeIndex < 16U);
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
        __assume(0);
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

// Original x87 inline assembly at 0x00470380; VC10 cannot emit FSINCOS from C++.
__declspec(noinline) void EclRunVec2::FromAngle(float angle, float radius) {
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}

__declspec(noinline) void EclRunResetInterpTimer(void *owner) {
    ZunTimer *timer = reinterpret_cast<ZunTimer *>(
        static_cast<unsigned char *>(owner) + offsetof(EclRunInterp, timer));
    timer->Initialize();
    timer->currentF = 0.0f;
    timer->current = 0;
    timer->previous = -1;
}

inline ZunTimer &EclScalarTimer(EclRunInterp &interp) {
    return *reinterpret_cast<ZunTimer *>(interp.timer);
}

inline void SetEclScalarTime(ZunTimer &timer, int current) {
    timer.Initialize();
    timer.current = current;
    timer.previous = current - 1;
    timer.currentF = (float)current;
}

__declspec(noinline) float EclRunInterpScalar(EclRunInterp *interp) {
    if (interp->duration > 0) {
        EclScalarTimer(*interp).Increment();
        if (EclScalarTimer(*interp).current >= interp->duration) {
            SetEclScalarTime(EclScalarTimer(*interp), interp->duration);
            interp->duration = 0;
            if (interp->mode != 7)
                return interp->goal;
            return interp->start;
        }
    }

    const unsigned int mode = (unsigned int)interp->mode;
    if (mode == 7) {
        const float result = interp->goal + interp->start;
        interp->start = result;
        return result;
    }
    if (mode == 17) {
        interp->start = interp->vel2 + interp->start;
        interp->vel2 = interp->goal + interp->vel2;
        return interp->start;
    }

    // The target rounds the timer ratio before evaluating Hermite terms.
    const float t = static_cast<float>(EclScalarTimer(*interp).currentF / (double)interp->duration);
    if (mode == 8) {
        const double minusOne = t - 1.0;
        const double twice = (double)t + t;
        const double oneMinus = 1.0 - t;
        const float goalWeight = (float)((t * t) * (3.0 - twice));
        const float startWeight = (float)((minusOne * minusOne) * (twice + 1.0));
        const float startTangent = (float)(oneMinus * oneMinus * t);
        const float goalTangent = (float)(minusOne * t * t);
        return goalWeight * interp->goal + startWeight * interp->start +
            startTangent * interp->vel1 + goalTangent * interp->vel2;
    }

    const unsigned int modeIndex = mode - 1;
    const float eased = modeIndex <= 15 ? EaseEclScalar(modeIndex, t) : t;
    const float result = (interp->goal - interp->start) * eased + interp->start;
    return result;
}

// Target 0x0041EB00. Each vector operation produces a pair of float results;
// Hermite products and partial sums must retain those rounding boundaries.
__declspec(noinline) EmVec2 *StepEnemyFramePair(EmInterp2D *interp, EmVec2 *result) {
    int duration = interp->duration;
    if (duration > 0) {
        ZunTimer *timer = reinterpret_cast<ZunTimer *>(&interp->timer);
        timer->Increment();
        duration = interp->duration;
        if (interp->timer.current >= duration) {
            timer->Initialize();
            timer->current = duration;
            timer->previous = duration - 1;
            timer->currentF = (float)duration;
            interp->duration = 0;
            if (interp->mode != 7) {
                *result = interp->end;
                return result;
            }
            *result = interp->start;
            return result;
        }
    }

    const unsigned int mode = (unsigned int)interp->mode;
    if (mode == 7) {
        interp->start = AddFramePair(interp->start, interp->end);
        *result = interp->start;
        return result;
    }
    if (mode == 17) {
        interp->start = AddFramePair(interp->start, interp->vel1);
        *result = interp->start;
        interp->vel1 = AddFramePair(interp->end, interp->vel1);
        return result;
    }

    float t = (float)((double)interp->timer.currentF / (double)duration);
    if (mode == 8) {
        const double u = t;
        const double minusOne = u - 1.0;
        const float startWeight = (float)(minusOne * minusOne * (u * 2.0 + 1.0));
        const float endWeight = (float)(u * u * (3.0 - u * 2.0));
        const float startTangent = (float)((1.0 - u) * (1.0 - u) * u);
        const float endTangent = (float)(minusOne * u * u);
        *result = AddFramePair(AddFramePair(AddFramePair(
            ScaleFramePair(interp->start, startWeight),
            ScaleFramePair(interp->end, endWeight)),
            ScaleFramePair(interp->vel0, startTangent)),
            ScaleFramePair(interp->vel1, endTangent));
        return result;
    }

    const unsigned int modeIndex = mode - 1;
    if (modeIndex <= 15)
        t = EaseEclScalar(modeIndex, t);
    EmVec2 delta = { interp->end.x - interp->start.x, interp->end.y - interp->start.y };
    *result = AddFramePair(ScaleFramePair(delta, t), interp->start);
    return result;
}
}
