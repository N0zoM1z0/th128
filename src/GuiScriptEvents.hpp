#pragma once

#include "AnmManager.hpp"

namespace th128 {

struct GuiDialogVmState {
    unsigned char unknown000[0x68];
    AnmId effectVm;

    void CreateEffect(int index, float x, float y, float value);
    void SetEffectValue(float value, int index);
};

extern int g_GuiStageBonuses[];
void AwardGuiStageBonus();

} // namespace th128
