#pragma once

#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "ZunTimer.hpp"

namespace th128 {

inline AnmVm *Ow6ResolveVm(AnmId *id) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm == 0) {
        id->id = 0;
    }
    return vm;
}

inline AnmVm *Ow6FindChild(AnmVm *vm, int scriptId) {
    for (AnmVmListNode *node = &vm->childNode; node != 0; node = node->next) {
        if (node->vm->anmScriptIndex == scriptId || (scriptId == -1 && node->vm != vm)) {
            return node->vm;
        }
    }
    return 0;
}

// ---- 0x00444FA0 / 0x00445010: title menu child-script visibility ----
struct Ow6TitleMenu {
    unsigned char pad000[0x2C8];
    AnmId anmIds[0xE0]; // +0x2C8

    void SetChildVisible(int scriptId);
    void ClearChildVisible(int slot, int scriptId);
};

// ---- 0x00425240 / 0x00425080: HUD gauge children and bonus teardown ----
struct Ow6Gui {
    unsigned char pad0000[0x68];
    AnmId gaugeVm;           // +0x68
    unsigned char pad006C[0x58CC - 0x6C];
    AnmId bonusLabel;        // +0x58CC
    AnmId bonusValue;        // +0x58D0
    unsigned char pad58D4[0x5A04 - 0x58D4];
    unsigned int flags;      // +0x5A04
    ZunTimer bonusTimer;     // +0x5A08

    void SetGaugeChildValue(float value, int index);
};
extern Ow6Gui *g_Ow6Gui; // 0x004B8950
void Ow6GuiEndBonus();

} // namespace th128
