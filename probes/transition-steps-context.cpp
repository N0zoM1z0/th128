#include "opus-wave18-context.cpp"
#include "../src/TransitionSteps.hpp"

extern "C" int __stdcall TransitionStepsProbe(ZunTimer *a, int x, ZunTimer *b, int y) {
    int result = OpusWave18Probe(a, x, b, y);
    using namespace th128;
    IbVec3 va = ((TransitionStep<IbVec3> *)a)->Step();
    IbVec3 vb = ((TransitionStep<IbVec3> *)b)->Step();
    IbVec2 sa = ((TransitionStep<IbVec2> *)a)->Step();
    IbVec2 sb = ((TransitionStep<IbVec2> *)b)->Step();
    float fa = ((TransitionStep<float> *)a)->Step();
    float fb = ((TransitionStep<float> *)b)->Step();
    result += ((TransitionStep<int> *)a)->Step() + ((TransitionStep<int> *)b)->Step();
    return result + (int)(va.x + vb.y + sa.x + sb.y + fa + fb);
}
