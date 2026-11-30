#pragma once

#include "AnmManager.hpp"
#include "Chain.hpp"
#include <stdlib.h>

namespace th128 {

struct GuiDialogState {
    unsigned char unknown000[0x40];
    AnmId vmIds[10];

    GuiDialogState *Destroy();
};

struct GuiVmStorage {
    AnmVm vm;

    ~GuiVmStorage() {
        if (vm.extraData != NULL)
            free(vm.extraData);
        vm.extraData = NULL;
    }
};

struct GuiRowState {
    int state;
    unsigned char unknown004[0x0C];
    int current;
    unsigned char unknown014[0x3C];
    int timer;
};

struct GuiStageState {
    unsigned char unknown000[8];
    ChainElem *calcElem;
    ChainElem *drawElem;
    GuiVmStorage worldVms[8];
    GuiVmStorage uiVms[8];
    GuiVmStorage inlineVmA;
    GuiVmStorage inlineVmB;
    AnmId digitVms[10];
    AnmId primaryLabel;
    AnmId secondaryLabel;
    unsigned char unknown5890[8];
    AnmId label5898;
    int values[10];
    AnmId id58C4;
    unsigned char unknown58C8[8];
    AnmId id58D0;
    unsigned char unknown58D4[0x20];
    ChainElem *chain58F4;
    unsigned char unknown58F8[0x0C];
    GuiRowState rows[3];
    unsigned char unknown5A00[4];
    unsigned int flags;
    unsigned char unknown5A08[0x14];
    GuiDialogState *dialog;
    void *dialogTable;
    unsigned char unknown5A24[0x10];
    AnmResource *resource;

    static void CleanupForStageChange();
    void ClearRowState(int index);
    void ClearDialogue();
    ~GuiStageState();
};

extern GuiStageState *g_GuiStageState;
extern unsigned int g_GuiStageFlags;
extern void *g_SavedGuiDialogTable;

} // namespace th128
