#include "EclArgDecode.hpp"

namespace th128 {
int EclArgVmView::DecodeInt(int index, int value) {
    if (context->curInstr->paramMask & (1 << index))
        value = context->GetIntVar(value);
    return value;
}
float EclArgVmView::DecodeFloat(int index, float value) {
    return (context->curInstr->paramMask & (1 << index))
        ? context->GetFloatVar(value) : value;
}
int EclArgEnemyView::DecodeInt(int index, int value) {
    EclContext *context = vm->context;
    if (context->curInstr->paramMask & (1 << index))
        value = context->GetIntVar(value);
    return value;
}
float EclArgEnemyView::DecodeFloat(int index, float value) {
    EclContext *context = vm->context;
    return (context->curInstr->paramMask & (1 << index))
        ? context->GetFloatVar(value) : value;
}
}
