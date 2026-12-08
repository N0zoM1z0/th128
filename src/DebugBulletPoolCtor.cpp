#include "DebugMenuOwnedPools.hpp"
#include <string.h>

namespace th128 {
// 0x004080E0: out-of-line copy of the bullet pool constructor; constructs the
// 2001 entries (EH vector constructor), clears the pool and publishes it.
DebugMenuBulletPool::DebugMenuBulletPool()
{
    memset(this, 0, sizeof(*this));
    g_DebugMenuBulletPool = this;
}

// 0x004282B0: out-of-line item pool constructor; constructs the 0x2CC
// entries (EH vector constructor), clears the pool, marks it and publishes it.
DebugMenuItemPool::DebugMenuItemPool()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_DebugMenuItemPool = this;
}
}
