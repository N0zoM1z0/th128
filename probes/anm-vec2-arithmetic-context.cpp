#include "AnmVec2Arithmetic.hpp"

extern "C" void __stdcall AnmVec2ArithmeticProbe(th128::AnmVec2Value *out, const th128::AnmVec2Value *a,
                                                 const th128::AnmVec2Value *b)
{
    *out = *a + *b;
}
