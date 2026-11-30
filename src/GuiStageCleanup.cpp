#include "GuiStageCleanup.hpp"
#include "AnmHelpers.hpp"
#include <stdlib.h>

namespace th128 {

GuiDialogState *GuiDialogState::Destroy() {
    AnmHelpers::DeleteVmByIdPtr(&vmIds[0]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[1]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[2]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[3]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[4]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[5]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[6]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[7]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[8]);
    AnmHelpers::DeleteVmByIdPtr(&vmIds[9]);
    ::operator delete(this);
    return this;
}

void GuiStageState::ClearRowState(int index) {
    rows[index].current = 0;
}

void GuiStageState::CleanupForStageChange() {
    GuiStageState *gui = g_GuiStageState;
    if (gui->dialog != NULL) {
        gui->dialog->Destroy();
        gui->dialog = NULL;
    }
    if ((g_GuiStageFlags & 9u) == 0) {
        g_AnmManager->ReleaseAnm(27);
        gui->rows[0].resource = NULL;
        if (gui->dialogTable != NULL) {
            free(gui->dialogTable);
            gui->dialogTable = NULL;
        }
        gui->dialogTable = NULL;
    }
}

} // namespace th128
