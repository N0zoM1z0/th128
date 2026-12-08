#include "GuiCoreWave.hpp"

#include <new>

namespace th128 {
// 0x00407770: clean up and free an enemy flag manager, returning the pointer.
GcwEnemyFlagMgr *DeleteEnemyFlagManager(GcwEnemyFlagMgr *flags)
{
    flags->Cleanup();
    ::operator delete(flags);
    return flags;
}
}
