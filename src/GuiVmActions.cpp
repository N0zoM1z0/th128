#include "GuiVmActions.hpp"
#include "AnmHelpers.hpp"

namespace th128 {

void GuiVmActionState::CreateRowVm() {
    if (g_GuiActionNextScene == 8 || (g_GuiStageFlags & 0x20u) != 0)
        return;
    rowResource->CreateVm(NULL, 0, 23, 0);
}

void GuiVmActionState::ReplacePlayerVm(int index) {
    AnmHelpers::DeleteVmByIdPtr(&playerVm);
    AnmId created = g_GuiActionPlayer->resource->CreateVm(NULL, index * 3 + 26, 23, 0);
    playerVm = created;
}

} // namespace th128
