#include "OpusWave14.hpp"
#include "AnmManager.hpp"

namespace th128 {

void UpdateTitleVmWithInterrupt2(int slot, Ow14TitleMenu *menu)
{
    g_AnmManager->SetInterruptAndUpdate(menu->ids[slot], 2);
}

void UpdateTitleVmWithInterrupt3(int slot, Ow14TitleMenu *menu)
{
    g_AnmManager->SetInterruptAndUpdate(menu->ids[slot], 3);
}

} // namespace th128
