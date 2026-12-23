#include "../src/EclVmRun.hpp"

// The original runner aligns its own frame instead of relying on
// RunAllContexts, so VC10 saw a caller it could not align. This stand-in is
// reached only through a pointer; the original path has not been identified.
static __declspec(noinline) int __stdcall EclRunUnalignedCaller(th128::EclRunContext *context,
                                                               float deltaTime) {
    return context->Run(deltaTime);
}

int (__stdcall *volatile g_EclRunUnalignedCaller)(th128::EclRunContext *, float) = EclRunUnalignedCaller;

extern "C" int __stdcall EclRunCallerProbe(th128::EclRunVm *vm, float deltaTime) {
    return vm->RunAllContexts(deltaTime) + g_EclRunUnalignedCaller(vm->activeContext, deltaTime);
}

// Enemy Calc at 0x0041685C..0x00416866 uses the same input/output vector.
extern "C" void __stdcall EclRotateInPlaceProbe(th128::EclRunVec2 *vector, float angle) {
    th128::EclRunRotateVec2(vector, vector, angle);
}
