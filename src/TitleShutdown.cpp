#include "TitleShutdown.hpp"
#include "CleanBatchC.hpp"
#include "Supervisor.hpp"
#include <stdlib.h>

namespace th128 {

inline void CutTitleChainEntry(Chain *chain, ChainElem *elem) {
    if (elem != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(reinterpret_cast<CbcChain *>(chain), reinterpret_cast<CbcChainElem *>(elem));
        g_Supervisor.LeaveCriticalSection(0);
    }
}

TitleInf::~TitleInf() {
    thread.Stop();
    CutTitleChainEntry(g_Chain, calcElem);
    CutTitleChainEntry(g_Chain, drawElem);
    g_AnmManager->ReleaseAnm(24);
    g_AnmManager->ReleaseAnm(25);
    for (int i = 0; i < 100; ++i) {
        Rw1ReplayManager *replay = replays[i];
        if (replay != NULL) {
            delete replay;
        }
    }
    if (selectedVm.id != 0) {
        AnmVm *vm = g_AnmManager->GetVmById(selectedVm);
        if (vm != NULL) {
            if (vm->stopCallback != NULL)
                vm->stopCallback(vm, 1);
            vm->currentFrame = 1;
            if (vm->childNode.previous == NULL) {
                for (AnmVmListNode *node = vm->childNode.next;
                     node != NULL; node = node->next) {
                    AnmVm *child = node->vm;
                    if (child->stopCallback != NULL)
                        child->stopCallback(child, 1);
                    child->currentFrame = 1;
                }
            }
        }
    }
    if (buffer != NULL) {
        free(buffer);
        buffer = NULL;
    }
    g_TitleInf = NULL;
}

} // namespace th128
