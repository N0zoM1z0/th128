#include "GuiStageCleanup.hpp"

AnmManager *g_AnmManager;

namespace th128 {
GuiStageState *g_GuiStageState;
int HasGuiDialogNameVm();
}

extern "C" int __stdcall GuiDialogVmCheckProbe(AnmManager *manager, AnmId id, AnmVm **resolved)
{
    *resolved = manager->GetVmById(id);
    return th128::HasGuiDialogNameVm();
}
