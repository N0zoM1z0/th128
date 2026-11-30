#include "../src/GuiOverlay.hpp"
#include "../src/AsciiNumber.hpp"
#include "gui-drawing-context.cpp"

extern "C" int __stdcall GuiOverlayProbe(
    th128::GuiStageState *a, th128::GuiStageState *b,
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot,
    const char *filename, ChainCallback callback,
    AnmVm *vm, AnmManager *manager) {
    return GuiDrawingProbe(a, b, dialog, id, slot, filename, callback, vm, manager);
}
