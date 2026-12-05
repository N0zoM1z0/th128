#include "EnemyScriptArgs.hpp"
#include "EnemyFrame.hpp"

namespace th128 {
__declspec(noinline) int ReadEnemyIntArg(const EnemyFrameData *enemy, int index)
{
    EclRunVm *vm = enemy->vm;
    return vm->activeContext->GetIntArg(index);
}

__declspec(noinline) float ReadEnemyFloatArg(const EnemyFrameData *enemy, int index)
{
    EclRunVm *vm = enemy->vm;
    return vm->activeContext->GetFloatArg(index);
}

__declspec(noinline) float *ReadEnemyFloatArgPtr(const EnemyFrameData *enemy, int index)
{
    EclRunContext *ctx = enemy->vm->activeContext;
    const EclRunInstr *instr = ctx->curInstr;
    if ((instr->paramMask & (1 << index)) != 0) {
        if (instr->fargs[index] >= 0.0f) {
            EclRunStack *stack = &ctx->stack;
            int offset = (int)instr->fargs[index];
            return reinterpret_cast<float *>(stack->data + (stack->bp + offset));
        }
        return ctx->owner->GetFloatVarPtr((int)instr->fargs[index]);
    }
    return 0;
}

__declspec(noinline) int *ReadEnemyIntArg0Ptr(const EnemyFrameData *enemy)
{
    EclRunContext *ctx = enemy->vm->activeContext;
    const EclRunInstr *instr = ctx->curInstr;
    if (instr->paramMask & 1) {
        const int id = instr->iargs[0];
        if (id >= 0) {
            EclRunStack &stack = ctx->stack;
            return reinterpret_cast<int *>(stack.data + (stack.bp + id));
        }
        return ctx->owner->GetIntVarPtr(id);
    }
    return 0;
}
}
