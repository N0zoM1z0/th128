#include "GuiDialogConstruction.hpp"
#include "GuiStageCleanup.hpp"
#include "LaserMotherHelpers.hpp"
#include <string.h>

namespace th128 {

static inline AnmVm *ResolveDialogVm(AnmId *id) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm == NULL)
        id->id = 0;
    return vm;
}

static inline void ResetDialogTimer(ZunTimer *timer) {
    timer->Initialize();
    timer->currentF = 0.0f;
    timer->current = 0;
    timer->previous = -1;
}

GuiDialogObject::GuiDialogObject(const unsigned char *newScript) {
    memset(this, 0, sizeof(*this));
    ResetDialogTimer(&timer004);
    ResetDialogTimer(&timer018);
    field150 = 0;
    ResetDialogTimer(&timer02C);
    script = newScript;

    AnmId created5 = g_GuiDialogResource->CreateVmByScript(0, NULL, 23, 0);
    vmIds[5] = created5;
    AnmResource *resource6;
    memcpy(&resource6, &g_GuiDialogResource, sizeof(resource6));
    AnmId created6 = resource6->CreateVmByScript(1, NULL, 23, 0);
    vmIds[6] = created6;
    ResolveDialogVm(&vmIds[5])->unknown4CC[4] = 21;
    ResolveDialogVm(&vmIds[5])->unknown4CC[5] = 21;
    ResolveDialogVm(&vmIds[6])->unknown4CC[4] = 21;
    ResolveDialogVm(&vmIds[6])->unknown4CC[5] = 21;
    AnmId created7 = g_GuiDialogResource->CreateVmByScript(2, NULL, 23, 0);
    vmIds[7] = created7;
    AnmId created8 = g_GuiDialogResource->CreateVmByScript(3, NULL, 23, 0);
    vmIds[8] = created8;
    ResolveDialogVm(&vmIds[7])->unknown4CC[4] = 21;
    ResolveDialogVm(&vmIds[7])->unknown4CC[5] = 21;
    ResolveDialogVm(&vmIds[8])->unknown4CC[4] = 21;
    ResolveDialogVm(&vmIds[8])->unknown4CC[5] = 21;
    ResolveDialogVm(&vmIds[5])->stateFlags |= 0x10u;
    ResolveDialogVm(&vmIds[6])->stateFlags |= 0x10u;
    ResolveDialogVm(&vmIds[7])->stateFlags |= 0x10u;
    ResolveDialogVm(&vmIds[8])->stateFlags |= 0x10u;

    position158 = GuiDialogPosition(8.0f, 0.0f, 0.0f);
    field184 = 0;
    position164 = GuiDialogPosition(8.0f, 0.0f, 0.0f);
    const GuiDialogPosition lastPosition(8.0f, 0.0f, 0.0f);
    memcpy(&position170, &lastPosition, 2 * sizeof(float));
    field188 = 0;
    textColor[0] = 0;
    textColor[1] = 0;
    textColor[2] = 0;
    field18C = 0;
    memcpy(&position170.z, &lastPosition.z, sizeof(float));

    ClearDialogueBullets();
    for (LmLaserNode *laser = g_LmLaserMgr->head18; laser != NULL; ) {
        LmLaserNode *next = laser->next;
        if (laser->state0C != 1)
            laser->vtbl->cancel(laser, 0, 0);
        laser = next;
    }
    ClearDialogueEnemies();
    flags &= ~0x10u;
    field19C = 192.0f;
    position1A0.x = 320.0f;
    position1A0.y = 0.0f;
    position1A0.z = 320.0f;
}

struct GuiDialogTableEntry {
    unsigned int unknown;
    unsigned int scriptOffset;
};

void __stdcall StartGuiDialog(int index) {
    GuiStageState *gui = g_GuiStageState;
    if (gui->dialog != NULL) {
        gui->dialog->Destroy();
        gui->dialog = NULL;
    }
    GuiDialogObject *dialog = new GuiDialogObject(
        static_cast<const unsigned char *>(gui->dialogTable) +
        static_cast<const GuiDialogTableEntry *>(gui->dialogTable)[index].scriptOffset);
    gui->dialog = reinterpret_cast<GuiDialogState *>(dialog);
    dialog->index = index;
    if (g_GuiDialogProgress != index + 1)
        g_GuiDialogProgressCounter = 0;
    g_GuiDialogProgress = index + 1;
}

} // namespace th128
