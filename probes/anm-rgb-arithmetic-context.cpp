#include "AnmRgbArithmetic.hpp"

extern "C" void __stdcall AnmRgbArithmeticProbe(th128::AnmRgbValue *out, const th128::AnmRgbValue *a,
                                                const th128::AnmRgbValue *b, float scale)
{
    out[0] = th128::SubtractAnmRgb(*a, *b);
    out[1] = *a + *b;
    out[2] = th128::ScaleAnmRgb(*a, scale);
}
