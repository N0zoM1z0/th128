#include "EndingLifetime.hpp"
#include "Supervisor.hpp"
#include <stdlib.h>
namespace th128 {
namespace {
inline AnmVm *FindTextVm(AnmManager *manager, unsigned int id) {
    if (id == 0) return NULL;
    for (AnmVmListNode *node = manager->worldVms; node != NULL; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (AnmVmListNode *node = manager->uiVms; node != NULL; node = node->next)
        if (node->vm->id == id) return node->vm;
    return NULL;
}
inline void CutEndingChain(CbcChain *chain, CbcChainElem *element) {
    if (element != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(chain, element);
        g_Supervisor.LeaveCriticalSection(0);
    }
}
inline void ReleaseEndingSlot(AnmManager *manager, unsigned int slot) {
    AnmResource *&resource = manager->loadedAnms[slot];
    if (resource != NULL) {
        resource->Release();
        delete resource;
        resource = NULL;
    }
}
}
EndingLifetimeState::~EndingLifetimeState() {
    thread.Stop();
    AnmManager *manager = g_AnmManager;
    for (int i = 0; i < 5; ++i) {
        AnmVm *vm = FindTextVm(manager, textVms[i].id);
        if (vm != NULL) {
            vm->flags |= 0x20000000U;
            if (vm->childNode.previous == NULL) {
                for (AnmVmListNode *child = vm->childNode.next; child != NULL; child = child->next)
                    child->vm->flags |= 0x20000000U;
            }
        }
        textVms[i].id = 0;
    }
}
EndingLifetimeOwner::~EndingLifetimeOwner() {
    CutEndingChain(g_EndingLifetimeChain, calc);
    CutEndingChain(g_EndingLifetimeChain, draw);
    if (state != NULL) delete state;
    AnmManager *manager = g_AnmManager;
    state = NULL;
    ReleaseEndingSlot(manager, 32);
    ReleaseEndingSlot(g_AnmManager, 33);
    ReleaseEndingSlot(g_AnmManager, 34);
    ReleaseEndingSlot(g_AnmManager, 35);
    if (file != NULL) {
        free(file);
        file = NULL;
    }
    file = NULL;
    g_EndingLifetimeOwner = NULL;
    g_EndingLifetimeAux = NULL;
}
void DestroyEndingLifetimeOwner() {
    EndingLifetimeOwner *owner = g_EndingLifetimeOwner;
    if (owner != NULL) {
        owner->~EndingLifetimeOwner();
        operator delete(owner);
    }
}
}
