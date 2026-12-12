#include "BulletLaunchViews.hpp"

namespace th128 {

// JP v1.00a 0x0040D110: scale both FSINCOS results before storing XY.
// VC10 does not emit the original FSINCOS sequence from C++.
__declspec(noinline) void BulletPolarVelocity::SetPolar(float angle, float radius)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}

} // namespace th128
