#include "mother-callbacks-context.cpp"
#include "../src/PauseVmCreation.hpp"

extern "C" int __stdcall PauseVmCreationProbe(th128::MotherDrawState *a,
    th128::MotherDrawState *b, CbcPauseObj *c, CbcPauseObj *d,
    const ZunVec3 *position, int script, int state, unsigned int flags,
    float x, float y) {
    int result = MotherCallbacksProbe(a, b, c, d, position, script, state, flags);
    th128::EnsurePauseVm(x, y);
    return result;
}
