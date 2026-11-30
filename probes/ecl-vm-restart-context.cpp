#include "ecl-vm-helpers-context.cpp"
#include "../src/EclVmRestart.hpp"

extern "C" int __stdcall EclVmRestartProbe(th128::EnemyVmBank *bank,
    EclVm *vm, EclContext *ctx, EclStack *stack, SptResourceInf *res,
    int a, int b, float fa, float fb, const char *name, void *buf, char tag) {
    bank->RestartBossDead();
    bank->RestartBossEscape();
    return EclVmHelpersProbe(vm, ctx, stack, res, a, b, fa, fb, name, buf, tag);
}
