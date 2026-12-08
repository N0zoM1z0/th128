#include "../src/OpusWave14.hpp"
#include "../src/AnmManager.hpp"

namespace th128 {
void UpdateHelpVmWithInterrupt2(int slot, Ow14HelpMenu *menu);
void UpdateHelpVmWithInterrupt3(int slot, Ow14HelpMenu *menu);
}

extern "C" void __stdcall HelpVmInterruptProbe(th128::Ow14HelpMenu *menu, AnmManager *manager,
                                               int slot, short interrupt)
{
    th128::UpdateHelpVmWithInterrupt2(slot, menu);
    th128::UpdateHelpVmWithInterrupt3(slot, menu);
    manager->SetInterruptAndUpdate(menu->ids[slot], interrupt);
}
