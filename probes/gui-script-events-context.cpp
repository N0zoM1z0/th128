#include "../src/GuiScriptEvents.hpp"
#include "gui-vm-actions-context.cpp"

extern "C" unsigned int __stdcall GuiScriptEventsProbe(
    th128::GuiDialogVmState *dialog,
    th128::GuiVmActionState *row, th128::GuiVmActionState *player,
    int index, AnmResource *resource, const ZunVec3 *position,
    int script, int state, unsigned int flags, AnmId *id,
    float x, float y, float value) {
    th128::AwardGuiStageBonus();
    dialog->CreateEffect(index, x, y, value);
    dialog->SetEffectValue(value, index);
    return GuiVmActionsProbe(row, player, index, resource, position, script, state, flags, id);
}
