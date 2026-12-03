#include "PlayerOptionVm.hpp"

extern "C" void __stdcall PlayerOptionVmProbe(const th128::PlayerOptionVmView *player, int index, AnmId *out)
{
    *out = player->GetOptionPrimaryVm(index);
}
