#include "EnemyScriptArgs.hpp"
#include "EnemyFrame.hpp"

namespace th128 {
int ReadEnemyIntArg(int index, const EnemyFrameData *enemy)
{
    EclRunVm *vm = enemy->vm;
    return vm->activeContext->GetIntArg(index);
}

float ReadEnemyFloatArg(int index, const EnemyFrameData *enemy)
{
    EclRunVm *vm = enemy->vm;
    return vm->activeContext->GetFloatArg(index);
}

float *ReadEnemyFloatArgPtr(int index, const EnemyFrameData *enemy)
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
}
