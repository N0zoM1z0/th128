#include "Chain.hpp"
#include "SoundMgrWave.hpp"
#include "SupervisorPauseHelpers.hpp"

namespace th128 {
int __fastcall SupervisorSceneCalc(void *arg);
}

extern "C" ChainCallback __stdcall SupervisorSceneCalcProbe(
    int lockIndex, th128::SmwSoundMgr *sound, const char *bgmArchive)
{
    // Retain the general unlock path alongside the dispatcher's fixed-index exits.
    g_SpSupervisor.UnlockCritSec(lockIndex);
    // Track startup is another real caller of the shared streaming teardown.
    if (sound != 0)
        sound->StartStreamingBgm(bgmArchive);
    return th128::SupervisorSceneCalc;
}
