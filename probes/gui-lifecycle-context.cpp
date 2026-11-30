#include "gui-stage-cleanup-context.cpp"

extern "C" th128::GuiDialogState *__stdcall GuiLifecycleProbe(
    th128::GuiStageState *a, th128::GuiStageState *b,
    th128::GuiDialogState *dialog, AnmId *id, unsigned int slot) {
    a->ClearDialogue();
    b->ClearDialogue();
    a->ClearRowState((int)slot);
    a->~GuiStageState();
    b->~GuiStageState();
    return GuiStageCleanupProbe(dialog, id, slot);
}
