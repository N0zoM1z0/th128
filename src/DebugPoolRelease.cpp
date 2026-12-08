#include "DebugPoolRelease.hpp"
#include "DebugMenuOwnedPools.hpp"
#include "LifecycleWaveA.hpp"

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

// Out-of-line self deletions of the two pools (no caller remains).
DebugMenuBulletPool *DeleteDebugBulletPool(DebugMenuBulletPool *pool)
{
    pool->~DebugMenuBulletPool();
    ::operator delete(pool);
    return pool;
}

DebugMenuItemPool *DeleteDebugItemPool(DebugMenuItemPool *pool)
{
    pool->~DebugMenuItemPool();
    ::operator delete(pool);
    return pool;
}

void DestroyLaserManager()
{
    LwaLaserMgr *lasers = g_LwaLaserMgr;
    if (lasers != 0) {
        lasers->~LwaLaserMgr();
        ::operator delete(lasers);
    }
}
}
