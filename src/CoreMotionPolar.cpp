#include "CoreMathHelpers.hpp"

// JP v1.00a 0x0046C1F0: ECX receiver, angle and radius on the stack.
// VC10 cannot generate the target's single FSINCOS from C++.
__declspec(noinline) void CoreFloat2::FromPolar(float angle, float radius)
{
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}
