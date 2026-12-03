#include "Chain.hpp"
#include "SupervisorPauseHelpers.hpp"

namespace th128 {
int __fastcall SupervisorSceneCalc(void *arg);
}

extern "C" ChainCallback __stdcall SupervisorSceneCalcProbe(int lockIndex)
{
    // Retain the general unlock path alongside the dispatcher's fixed-index exits.
    g_SpSupervisor.UnlockCritSec(lockIndex);
    return th128::SupervisorSceneCalc;
}
