#pragma once

#include "AnmManager.hpp"

namespace th128 {

struct GuiDialogState {
    unsigned char unknown000[0x40];
    AnmId vmIds[10];

    GuiDialogState *Destroy();
};

struct GuiStageState {
    unsigned char unknown000[0x5904];
    int dialogState;
    unsigned char unknown5908[0x114];
    GuiDialogState *dialog;
    void *dialogTable;

    static void CleanupForStageChange();
};

extern GuiStageState *g_GuiStageState;
extern unsigned int g_GuiStageFlags;

} // namespace th128
