#include "CleanBatchB.hpp"
#include "LifecycleWaveB.hpp"
#include "OpusWave19.hpp"
#include <new>

namespace th128 {
struct StartupPauseManager;

static_assert(sizeof(CbbReplayMenu) == 0x2e0, "pause menu allocation size");

StartupPauseManager *CreateStartupPauseManager() {
    CbbReplayMenu *menu = new CbbReplayMenu();
    // The lifecycle/registration files describe different views of this
    // allocation. The global slot is published by the constructor.
    if (reinterpret_cast<Ow19TimedPair *>(menu)->Register() != 0) {
        if (menu != NULL) {
            reinterpret_cast<LwbPauseOrReplay *>(menu)->~LwbPauseOrReplay();
            ::operator delete(menu);
        }
        return NULL;
    }
    return reinterpret_cast<StartupPauseManager *>(menu);
}
}
