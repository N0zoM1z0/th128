#include "MotherExit.hpp"
#include "MotherShutdown.hpp"
#include "GameThreadHelpers.hpp"
#include "TitleArchiveHelpers.hpp"
#include "EndingIceWave.hpp"
#include "ReplayWave1.hpp"
#include "LifecycleWaveB.hpp"

namespace th128 {

void ExitMotherScenes() {
    g_MotherExitMode = 0;
    GtGameThread *game = g_GtGameThread;
    if (game != NULL) {
        GtGameThreadDtor(game);
        ::operator delete(game);
    }
    TaTitleMgrExact *title = g_TaTitleMgr;
    if (title != NULL) {
        TaTitleDtor(title);
        ::operator delete(title);
    }
    MotherLifecycle *mother = g_MotherLifecycle;
    if (mother != NULL) {
        mother->~MotherLifecycle();
        ::operator delete(mother);
    }
    EiwEnding *ending = g_EiwEnding;
    if (ending != NULL) {
        ending->~EiwEnding();
        ::operator delete(ending);
    }
    Rw1ReplayManager *replay = g_Rw1ReplayManager;
    if (replay != NULL) {
        replay->~Rw1ReplayManager();
        ::operator delete(replay);
    }
    LwbHelpInf *help = g_LwbHelpInf;
    if (help != NULL) {
        help->Shutdown();
        ::operator delete(help);
    }
}

} // namespace th128
