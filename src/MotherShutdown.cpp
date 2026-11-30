#include "MotherShutdown.hpp"
#include "AnmManager.hpp"
#include "OpusWave19.hpp"
#include "CleanBatchC.hpp"
#include "Supervisor.hpp"

namespace th128 {

inline void CutMotherChainEntry(Chain *chain, ChainElem *elem) {
    if (elem != NULL) {
        g_Supervisor.EnterCriticalSection(0);
        CbcChainCut(reinterpret_cast<CbcChain *>(chain), reinterpret_cast<CbcChainElem *>(elem));
        g_Supervisor.LeaveCriticalSection(0);
    }
}

MotherLifecycle::~MotherLifecycle() {
    thread.Stop();
    CutMotherChainEntry(g_Chain, calcElem);
    CutMotherChainEntry(g_Chain, drawElem);
    Ow19ReleaseStageAnms();
    g_AnmManager->ReleaseAnm(1);
    g_MotherLifecycle = NULL;
    MotherTextState *text = g_MotherTextState;
    if (text != NULL) {
        DestroyMotherTextState(text);
        ::operator delete(text);
    }
    g_AnmManager->ReleaseAnm(0);
    SaveMotherScores();
    delete g_MotherScoreState;
    g_MotherScoreState = NULL;
}

} // namespace th128
