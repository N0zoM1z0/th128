#include "SupervisorLocks.hpp"

namespace th128 {
void SupervisorLocks::InitializeLocks()
{
    flags |= 0x8000U;
    for (int i = 0; i < 12; ++i)
        ::InitializeCriticalSection(&sections[i]);
}

void SupervisorLocks::DeleteLocks()
{
    flags &= ~0x8000U;
    for (int i = 0; i < 12; ++i)
        ::DeleteCriticalSection(&sections[i]);
}
}
