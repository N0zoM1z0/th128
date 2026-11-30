#include "GuiStageCleanup.hpp"
#include "AnmHelpers.hpp"
#include "AnmResource.hpp"
#include "CleanBatchC.hpp"
#include "Supervisor.hpp"

namespace th128 {

inline AnmVm *FindGuiVm(AnmId id) {
    if (id.id == 0)
        return NULL;
    for (AnmVmListNode *node = g_AnmManager->worldVms; node != NULL; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    for (AnmVmListNode *node = g_AnmManager->uiVms; node != NULL; node = node->next) {
        if (node->vm->id == id.id)
            return node->vm;
    }
    return NULL;
}

inline void CutGuiChainEntry(Chain *chain, ChainElem *elem) {
    if (elem != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(reinterpret_cast<CbcChain *>(chain), reinterpret_cast<CbcChainElem *>(elem));
        g_Supervisor.LeaveCriticalSection(0);
    }
}

void GuiStageState::ClearDialogue() {
    if (dialog != NULL) {
        dialog->Destroy();
        dialog = NULL;
    }
    if ((g_GuiStageFlags & 9u) == 0) {
        if (dialogTable != NULL) {
            free(dialogTable);
            dialogTable = NULL;
        }
        dialogTable = NULL;
        g_SavedGuiDialogTable = NULL;
    } else {
        g_SavedGuiDialogTable = dialogTable;
    }
    if (calcElem != NULL)
        calcElem->flags &= ~2u;
    AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
    AnmHelpers::DeleteVmByIdPtr(&secondaryLabel);
    AnmHelpers::DeleteVmByIdPtr(&label5898);
    for (int i = 0; i < 10; ++i)
        values[i] = 0;
    for (int i = 0; i < 10; ++i) {
        AnmVm *vm = FindGuiVm(digitVms[i]);
        if (vm != NULL) {
            vm->flags |= 0x20000000u;
            if (vm->childNode.previous == NULL) {
                for (AnmVmListNode *node = vm->childNode.next; node != NULL; node = node->next)
                    node->vm->flags |= 0x20000000u;
            }
        }
        digitVms[i].id = 0;
    }
    ClearRowState(0);
    ClearRowState(1);
    ClearRowState(2);
    flags |= 0xE0u;
    rows[0].timer = 0;
    rows[1].timer = 0;
    rows[2].timer = 0;
}

GuiStageState::~GuiStageState() {
    ClearDialogue();
    CutGuiChainEntry(g_Chain, calcElem);
    CutGuiChainEntry(g_Chain, drawElem);
    CutGuiChainEntry(g_Chain, chain58F4);
    calcElem = NULL;
    AnmHelpers::DeleteVmByIdPtr(&id58C4);
    AnmHelpers::DeleteVmByIdPtr(&id58D0);
    for (int i = 0; i < 10; ++i)
        g_AnmManager->DeleteVmById(&digitVms[i].id);
    AnmManager *manager = g_AnmManager;
    manager->MarkResourceVmsForDelete(resource);
    manager->ReleaseAnm(27);
    rows[0].resource = NULL;
    g_GuiStageState = NULL;
}

} // namespace th128
