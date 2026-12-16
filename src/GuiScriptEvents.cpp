#include "GuiScriptEvents.hpp"
#include "GuiStageCleanup.hpp"
#include "ReplayInitBatch.hpp"
#include "AnmHelpers.hpp"

namespace th128 {

static inline AnmVm *ResolveEffectVm(AnmId *id) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm == NULL)
        id->id = 0;
    return vm;
}

static inline AnmVm *FindEffectChild(AnmId *id, int script) {
    AnmVm *vm = ResolveEffectVm(id);
    for (AnmVmListNode *node = &vm->childNode; node != NULL; node = node->next) {
        if (node->vm->anmScriptIndex == script || (script == -1 && node->vm != vm))
            return node->vm;
    }
    return NULL;
}

void AwardGuiStageBonus() {
    GuiStageState *gui = g_GuiStageState;
    AnmId created = gui->resource->CreateVmByScript(82, NULL, 23, 0);
    gui->id58CC = created;
    int bonus = g_GuiStageBonuses[g_RibGameState.stageNum];
    gui->unknown5A38 = bonus;
    g_RibGameState.score += bonus / 10;
    if (g_RibGameState.score >= 1000000000)
        g_RibGameState.score = 999999999;
    gui->flags |= 0x100u;
    gui->timer5A08.Initialize();
    gui->timer5A08.currentF = 0.0f;
    gui->timer5A08.current = 0;
    gui->timer5A08.previous = -1;
}

void GuiDialogVmState::CreateEffect(int index, float x, float y, float value) {
    AnmHelpers::DeleteVmByIdPtr(&effectVm);
    ZunVec3 position;
    position.x = x;
    position.y = y;
    position.z = 0.0f;
    AnmId created = g_GuiStageState->resource->CreateVmByScript(index + 156, &position, 23, 0);
    effectVm = created;
    FindEffectChild(&effectVm, index + 138)->floatVariables[0] = value;
    FindEffectChild(&effectVm, index + 150)->floatVariables[0] = value;
}

void GuiDialogVmState::SetEffectValue(float value, int index) {
    FindEffectChild(&effectVm, index + 138)->floatVariables[0] = value;
    FindEffectChild(&effectVm, index + 150)->floatVariables[0] = value;
}

} // namespace th128
