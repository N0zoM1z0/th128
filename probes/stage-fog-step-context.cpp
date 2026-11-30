#include "../src/StageFogStep.hpp"

extern "C" int __stdcall StageFogStepProbe(th128::StageFogStep *a,
    th128::StageFogStep *b, StageFog *out) {
    *out = a->Step();
    *out = b->Step();
    return (int)a->EvalProgress() + (int)b->EvalProgress();
}
