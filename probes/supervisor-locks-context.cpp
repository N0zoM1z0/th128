#include "SupervisorLocks.hpp"

extern "C" void __stdcall SupervisorLocksProbe(th128::SupervisorLocks *supervisor)
{
    supervisor->InitializeLocks();
    supervisor->DeleteLocks();
}
