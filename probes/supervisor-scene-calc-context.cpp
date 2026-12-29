#include "Chain.hpp"
#include "SoundMgrWave.hpp"
#include "SupervisorPauseHelpers.hpp"

namespace th128 {
int __fastcall SupervisorSceneCalc(void *arg);
}

extern "C" ChainCallback __stdcall SupervisorSceneCalcProbe(int lockIndex, th128::SmwSoundMgr *sound)
{
    // Retain the general unlock path alongside the dispatcher's fixed-index exits.
    g_SpSupervisor.UnlockCritSec(lockIndex);
    // The startup loader opens the retail archive on this real stop caller.
    if (sound != 0)
        sound->StartStreamingBgm("thbgm.dat");
    return th128::SupervisorSceneCalc;
}
