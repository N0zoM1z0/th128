#include "gui-construction-context.cpp"

extern "C" int __stdcall GuiResourcesProbe(
    th128::GuiStageState *a, th128::GuiStageState *b,
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot,
    const char *filename, ChainCallback callback) {
    int result = th128::InitializeGuiResources(a);
    result += th128::InitializeGuiResources(b);
    GuiConstructionProbe(a, b, dialog, id, slot, filename, callback);
    return result;
}
