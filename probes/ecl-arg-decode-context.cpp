#include "ecl-vm-helpers-context.cpp"
#include "../src/EclArgDecode.hpp"

extern "C" int __stdcall EclArgDecodeProbe(
    EclVm *vm, EclContext *ctx, EclStack *stk, SptResourceInf *res,
    int a, int b, float fa, float fb, const char *name, void *buf, char tag)
{
    int result = EclVmHelpersProbe(vm, ctx, stk, res, a, b, fa, fb, name, buf, tag);
    th128::EclArgVmView *v = (th128::EclArgVmView *)vm;
    th128::EclArgEnemyView *e = (th128::EclArgEnemyView *)buf;
    result += v->DecodeInt(a, b) + v->DecodeInt(b, a);
    result += (int)(v->DecodeFloat(a, fa) + v->DecodeFloat(b, fb));
    result += e->DecodeInt(a, b) + e->DecodeInt(b, a);
    result += (int)(e->DecodeFloat(a, fa) + e->DecodeFloat(b, fb));
    return result;
}
