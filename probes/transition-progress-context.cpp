#include "transition-steps-context.cpp"
#include "../src/TransitionProgress.hpp"

extern "C" int __stdcall TransitionProgressProbe(ZunTimer *a, int x, ZunTimer *b, int y) {
    int result = TransitionStepsProbe(a, x, b, y);
    using namespace th128;
    float f = ((TransitionProgress<float> *)a)->EvalProgress() + ((TransitionProgress<float> *)b)->EvalProgress();
    f += ((TransitionProgress<IbVec3> *)a)->EvalProgress() + ((TransitionProgress<IbVec3> *)b)->EvalProgress();
    f += ((TransitionProgress<IbVec2> *)a)->EvalProgress() + ((TransitionProgress<IbVec2> *)b)->EvalProgress();
    f += ((TransitionProgress<StageFog> *)a)->EvalProgress() + ((TransitionProgress<StageFog> *)b)->EvalProgress();
    return result + (int)f;
}
