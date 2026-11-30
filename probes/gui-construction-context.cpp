#include "gui-lifecycle-context.cpp"

extern "C" th128::GuiDialogState *__stdcall GuiConstructionProbe(
    th128::GuiStageState *a, th128::GuiStageState *b,
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot,
    const char *filename, ChainCallback callback) {
    th128::GuiDialogState *result = GuiLifecycleProbe(a, b, dialog, id, slot);
    AnmManager::PreloadAnm((int)slot, filename);
    g_Chain->CreateAndRegisterCalc(callback, a, (int)slot);
    th128::GuiStageState *gui = th128::GuiStageState::Create();
    delete gui;
    return result;
}
