#include "DebugPoolRelease.hpp"
#include "DebugMenuOwnedPools.hpp"

namespace th128 {
void DestroyDebugBullets()
{
    DebugMenuBulletPool *pool = g_DebugMenuBulletPool;
    if (pool != 0) {
        pool->~DebugMenuBulletPool();
        ::operator delete(pool);
    }
}

void DestroyDebugItems()
{
    DebugMenuItemPool *pool = g_DebugMenuItemPool;
    if (pool != 0) {
        pool->~DebugMenuItemPool();
        ::operator delete(pool);
    }
}
}
