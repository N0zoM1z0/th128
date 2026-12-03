#include "GuiStageCleanup.hpp"
#include "GuiDialogConstruction.hpp"

namespace th128 {
int HasGuiDialogNameVm()
{
    GuiDialogObject *dialog = reinterpret_cast<GuiDialogObject *>(g_GuiStageState->dialog);
    if (dialog != 0) {
        const AnmId id = dialog->nameVm;
        AnmVm *vm = g_AnmManager->GetVmById(id);
        if (vm == 0)
            dialog->nameVm.id = 0;
        else
            return 1;
    }
    return 0;
}
}
