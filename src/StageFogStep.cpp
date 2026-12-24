#include "StageFogStep.hpp"
#include "StageFogInline.hpp"

namespace th128 {
inline void SetFogStepTimer(ZunTimer &timer, int value) {
    timer.Initialize();
    timer.current = value;
    timer.previous = value - 1;
    timer.currentF = (float)value;
}

StageFog StageFogStep::Step() {
    StageFog result;
    if (duration > 0) {
        timer.Increment();
        if (timer.current >= duration) {
            SetFogStepTimer(timer, duration);
            duration = 0;
            if (mode != 7)
                return end;
            return start;
        }
    }
    if (mode == 7) {
        StageFog current = start;
        const StageFog &target = end;
        result = current + target;
        start = result;
        return result;
    }
    if (mode == 17) {
        StageFog current = start;
        result = vel1 + current;
        start = result;
        vel1 = vel1 + end;
        return result;
    }
    if (mode == 8) {
        float t = timer.currentF / (float)duration;
        double tm1 = t - 1.0;
        float w0 = (float)((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0));
        float w1 = (float)(t * t * (3.0 - 2.0 * t));
        float w2 = (float)((1.0 - t) * (1.0 - t) * t);
        float w3 = (float)(tm1 * t * t);
        result = start * w0 + end * w1 + vel0 * w2 + vel1 * w3;
        return result;
    }
    float t = EvalProgress();
    result = (end - start) * t + start;
    return result;
}
}
