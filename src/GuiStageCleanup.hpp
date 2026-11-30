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
    AnmResource *resource;
    unsigned char unknown004[0x0C];
    int current;
    unsigned char unknown014[0x3C];
    int timer;
};

struct GuiStageState {
    unsigned int ownerFlags;
    unsigned char unknown004[4];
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
    unsigned int unknown58C8;
    AnmId id58CC;
    AnmId id58D0;
    AnmId id58D4;
    int field58D8;
    unsigned int unknown58DC;
    ZunTimer timer58E0;
    ChainElem *chain58F4;
    unsigned int unknown58F8;
    int scoreSnapshot;
    unsigned int unknown5900;
    GuiRowState rows[3];
    unsigned char unknown5A00[4];
    unsigned int flags;
    ZunTimer timer5A08;
    GuiDialogState *dialog;
    void *dialogTable;
    int field5A24;
    unsigned int unknown5A28;
    int field5A2C;
    unsigned int unknown5A30;
    AnmResource *resource;
    unsigned int unknown5A38;
    int field5A3C;

    GuiStageState();
    static GuiStageState *Create();
    int Initialize();
    static void CleanupForStageChange();
    void ClearRowState(int index);
    void ClearDialogue();
    ~GuiStageState();
};

extern GuiStageState *g_GuiStageState;
extern unsigned int g_GuiStageFlags;
extern void *g_SavedGuiDialogTable;
int __stdcall InitializeGuiResources(GuiStageState *gui);

} // namespace th128
