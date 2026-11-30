#include "../src/GuiStageCleanup.hpp"
#include "../src/AnmHelpers.hpp"

extern "C" th128::GuiDialogState *__stdcall GuiStageCleanupProbe(
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot) {
    th128::GuiStageState::CleanupForStageChange();
    AnmHelpers::DeleteVmByIdPtr(id);
    g_AnmManager->ReleaseAnm(slot);
    return dialog->Destroy();
}
