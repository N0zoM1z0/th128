#include "OpusWave14.hpp"
#include "AnmManager.hpp"

namespace th128 {

// 0x004278D0 / 0x004278F0: the help menu's slot-indexed interrupt updates,
// the Ow14HelpMenu (+0x100 id table) twins of the title menu helpers.
void UpdateHelpVmWithInterrupt2(int slot, Ow14HelpMenu *menu)
{
    g_AnmManager->SetInterruptAndUpdate(menu->ids[slot], 2);
}

void UpdateHelpVmWithInterrupt3(int slot, Ow14HelpMenu *menu)
{
    g_AnmManager->SetInterruptAndUpdate(menu->ids[slot], 3);
}

} // namespace th128
