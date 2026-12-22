#include "LaserDraw.hpp"

namespace th128 {
typedef char LaserLineDrawVms[(offsetof(LaserLineDraw, vms) == 0x914) ? 1 : -1];

namespace {
__forceinline void SetScreenPosition(AnmVm &vm, const ZunVec3 &position) {
    vm.secondaryPosition.x = position.x + 128.0 + 192.0;
    vm.secondaryPosition.y = position.y + 16.0;
    vm.secondaryPosition.z = position.z;
}
}

int LaserLineDraw::Draw()
{
    SetScreenPosition(vms[0], position);
    vms[0].unknown02C = AddAngles(angle, 1.5707964f);
    vms[0].flags |= 4;
    vms[0].Draw(g_AnmManager);

    // Tip marker: the beam end, computed in place in the sprite's position.
    AnmVm &tipVm = vms[2];
    FreezeSweepPoint &tip = reinterpret_cast<FreezeSweepPoint &>(tipVm.secondaryPosition);
    tip.SetPolar(angle, length);
    tip.z = 0.0f;
    tip.x += position.x;
    tip.y += position.y;
    SetScreenPosition(tipVm, tip);
    tipVm.Draw(g_AnmManager);

    if (startOffset == 0.0f) {
        vms[1].secondaryPosition.x = position.x + 128.0 + 192.0;
        vms[1].secondaryPosition.y = position.y + 16.0;
        vms[1].secondaryPosition.z = position.z;
        vms[1].Draw(g_AnmManager);
    }
    return 0;
}
}
