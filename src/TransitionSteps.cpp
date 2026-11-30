#include "TransitionSteps.hpp"

namespace th128 {

    float __stdcall TransitionEase(unsigned int modeIndex, float t)
    {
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
        return 0.0f;
    }


inline void AssignTransitionTimer(ZunTimer &timer, int value) {
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}

template <typename T>
T TransitionStep<T>::Step() {
    if (duration > 0) {
        timer.Increment();
        if (timer.current >= duration) {
            AssignTransitionTimer(timer, duration);
            duration = 0;
            if (mode != 7) {
                return end;
            }
            return start;
        }
    }

    if (mode == 7) {
        T cur = start;
        start = end + cur;
        return start;
    }
    if (mode == 17) {
        T cur = start;
        start = vel1 + cur;
        vel1 = end + vel1;
        return start;
    }

    float t = timer.currentF / (float)duration;
    if (mode == 8) {
        float w0 = (float)((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0));
        float w1 = (float)(t * t * (3.0 - 2.0 * t));
        float w2 = (float)((1.0 - t) * (1.0 - t) * t);
        float w3 = (float)((t - 1.0) * t * t);
        T result;
        result = start * w0 + end * w1 + vel0 * w2 + vel1 * w3;
        return result;
    }

    unsigned int m = (unsigned int)(mode - 1);
    float eased = (m <= 15u) ? TransitionEase(m, t) : t;
    T result;
    result = (end - start) * eased + start;
    return result;
}

template <>
float TransitionStep<float>::Step() {
    if (duration > 0) {
        timer.Increment();
        if (timer.current >= duration) {
            AssignTransitionTimer(timer, duration);
            duration = 0;
            if (mode != 7) {
                return end;
            }
            return start;
        }
    }

    if (mode == 7) {
        float cur = start;
        start = end + cur;
        return start;
    }
    if (mode == 17) {
        float cur = start;
        start = vel1 + cur;
        vel1 = end + vel1;
        return start;
    }

    float t = timer.currentF / (float)duration;
    if (mode == 8) {
        return (float)(t * t * (3.0 - 2.0 * t)) * end
            + (float)((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0)) * start
            + (float)((1.0 - t) * (1.0 - t) * t) * vel0
            + (float)((t - 1.0) * t * t) * vel1;
    }

    unsigned int m = (unsigned int)(mode - 1);
    float eased = (m <= 15u) ? TransitionEase(m, t) : t;
    float result;
    result = (end - start) * eased + start;
    return result;
}

template <>
int TransitionStep<int>::Step() {
    if (duration > 0) {
        timer.Increment();
        if (timer.current >= duration) {
            AssignTransitionTimer(timer, duration);
            duration = 0;
            if (mode != 7) {
                return end;
            }
            return start;
        }
    }

    if (mode == 7) {
        int cur = start;
        start = end + cur;
        return start;
    }
    if (mode == 17) {
        int cur = start;
        start = vel1 + cur;
        vel1 = end + vel1;
        return start;
    }

    float t = timer.currentF / (float)duration;
    if (mode == 8) {
        return (int)((float)(t * t * (3.0 - 2.0 * t)) * end
            + (float)((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0)) * start
            + (float)((1.0 - t) * (1.0 - t) * t) * vel0
            + (float)((t - 1.0) * t * t) * vel1);
    }

    unsigned int m = (unsigned int)(mode - 1);
    float eased = (m <= 15u) ? TransitionEase(m, t) : t;
    int result;
    result = (end - start) * eased + start;
    return result;
}

template struct TransitionStep<IbVec3>;
template struct TransitionStep<IbVec2>;


} // namespace th128
