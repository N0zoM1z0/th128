#pragma once
#include "InterpBatch1.hpp"
#include "ZunTimer.hpp"

namespace th128 {
template <typename T>
struct TransitionStep {
    T start, end, vel0, vel1;
    ZunTimer timer;
    int duration;
    int mode;
    T Step();
};
float __stdcall TransitionEase(unsigned int mode, float t);
}
