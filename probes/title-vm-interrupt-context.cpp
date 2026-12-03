#include "OpusWave14.hpp"
#include "AnmManager.hpp"

namespace th128 {
void UpdateTitleVmWithInterrupt2(int slot, Ow14TitleMenu *menu);
void UpdateTitleVmWithInterrupt3(int slot, Ow14TitleMenu *menu);
}

extern "C" void __stdcall TitleVmInterruptProbe(th128::Ow14TitleMenu *menu, AnmManager *manager,
                                                int slot, short interrupt)
{
    th128::UpdateTitleVmWithInterrupt2(slot, menu);
    th128::UpdateTitleVmWithInterrupt3(slot, menu);
    manager->SetInterruptAndUpdate(menu->ids[slot], interrupt);
}
