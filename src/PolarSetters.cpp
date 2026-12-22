#include "AnmWave3.hpp"

// Two more copies of the engine's FSINCOS position setter, one per owning
// type. The original emits each with x87 inline assembly, which VC10 cannot
// produce from C++.
namespace th128 {
struct BulletEdgeHeading {
    float x, y;
    void SetPolar(float angle, float radius);
};

// 0x004630A0, used by the circle drawers.
void Aw3Vertex::SetPolar(float angle, float radius)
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

// 0x0040CF80, used by the delayed edge-reflect bullet step.
void BulletEdgeHeading::SetPolar(float angle, float radius)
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
}
