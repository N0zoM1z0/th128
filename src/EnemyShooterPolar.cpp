#include "EnemyExtension.hpp"

namespace th128
{

// 0x0041F750: x87 FSINCOS with both results scaled before the binary32 XY
// stores; VC10 cannot emit this from C++.
void EnemyShooterPosition::SetPolar(float angle, float distance)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul distance
        fstp dword ptr [eax]
        fmul distance
        fstp dword ptr [eax + 4]
    }
}

} // namespace th128
