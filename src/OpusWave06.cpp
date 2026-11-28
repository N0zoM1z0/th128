#include "OpusWave06.hpp"

namespace th128 {

void Ow6TitleMenu::SetChildVisible(int scriptId) {
    AnmVm *vm = Ow6ResolveVm(&anmIds[0xD2]);
    Ow6FindChild(vm, scriptId)->flags |= 2U;
}

void Ow6TitleMenu::ClearChildVisible(int slot, int scriptId) {
    AnmVm *vm = Ow6ResolveVm(&anmIds[slot]);
    Ow6FindChild(vm, scriptId)->flags &= ~2U;
}

void Ow6Gui::SetGaugeChildValue(float value, int index) {
    Ow6FindChild(Ow6ResolveVm(&gaugeVm), index + 0x8A)->floatVariables[0] = value;
    Ow6FindChild(Ow6ResolveVm(&gaugeVm), index + 0x96)->floatVariables[0] = value;
}

void Ow6GuiEndBonus() {
    Ow6Gui *gui = g_Ow6Gui;
    g_AnmManager->StopVmById(gui->bonusLabel, 1);
    g_AnmManager->StopVmById(gui->bonusValue, 1);
    gui->flags &= ~0x100U;
    gui->bonusTimer.Initialize();
    gui->bonusTimer.currentF = 0.0f;
    gui->bonusTimer.current = 0;
    gui->bonusTimer.previous = -1;
}

} // namespace th128
