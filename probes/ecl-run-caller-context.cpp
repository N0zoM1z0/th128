#include "../src/EclVmRun.hpp"

extern "C" int __stdcall EclRunCallerProbe(th128::EclRunVm *vm, float deltaTime) {
    return vm->RunAllContexts(deltaTime);
}
