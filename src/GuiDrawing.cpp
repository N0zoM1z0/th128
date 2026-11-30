#include "GuiDrawing.hpp"
#include "EnemyGetFloatVar.hpp"

namespace th128 {

int __stdcall DrawGui(GuiStageState *gui) {
    for (int i = 0; i < 8; ++i)
        gui->worldVms[i].vm.Draw(g_AnmManager);
    for (int i = 0; i < 8; ++i)
        gui->uiVms[i].vm.Draw(g_AnmManager);
    if (g_EgfEnemyManager != NULL && g_EgfEnemyManager->boss != NULL) {
        unsigned int flags = g_EgfEnemyManager->boss->flags;
        if (((~(flags >> 5)) & 1u) && ((~flags) & 1u))
            gui->inlineVmB.vm.Draw(g_AnmManager);
    }
    return 1;
}

int __fastcall GuiDrawCallback(void *gui) {
    return DrawGui(static_cast<GuiStageState *>(gui));
}

} // namespace th128
