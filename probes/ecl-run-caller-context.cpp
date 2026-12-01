#include "../src/EclVmRun.hpp"

extern "C" int __stdcall EclRunCallerProbe(th128::EclRunVm *vm, float deltaTime) {
    return vm->RunAllContexts(deltaTime);
}

// Enemy Calc at 0x0041685C..0x00416866 uses the same input/output vector.
extern "C" void __stdcall EclRotateInPlaceProbe(th128::EclRunVec2 *vector, float angle) {
    th128::EclRunRotateVec2(vector, vector, angle);
}
