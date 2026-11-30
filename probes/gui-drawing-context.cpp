#include "../src/GuiDrawing.hpp"
#include "gui-resources-context.cpp"

extern "C" int __stdcall GuiDrawingProbe(
    th128::GuiStageState *a, th128::GuiStageState *b,
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot,
    const char *filename, ChainCallback callback,
    AnmVm *vm, AnmManager *manager) {
    int result = vm->Draw(manager);
    GuiResourcesProbe(a, b, dialog, id, slot, filename, callback);
    return result;
}
