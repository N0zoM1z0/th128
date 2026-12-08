#pragma once
#include "Chain.hpp"
#include "AnmManager.hpp"
#include "BulletEntryLifecycle.hpp"
#include "ItemLaserHelpers.hpp"
namespace th128 {
struct DebugMenuBulletPool {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
    BulletEntryLifecycle *nextBullet;
    unsigned char unknown014[0x64 - 0x14];
    BulletEntryLifecycle entries[0x7D1];
    AnmResource *resource;
    DebugMenuBulletPool();
    ~DebugMenuBulletPool();
    int Initialize();
};
struct DebugMenuItemPool {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
    unsigned int unknown010;
    IlItemEntry entries[0x2CC];
    int unknown1CAB14, field1CAB18, unknown1CAB1C, field1CAB20;
    DebugMenuItemPool();
    ~DebugMenuItemPool();
};
typedef char DebugMenuBulletResource[(offsetof(DebugMenuBulletPool, resource) == 0x8A7F9C) ? 1 : -1];
typedef char DebugMenuItemsOffset[(offsetof(DebugMenuItemPool, entries) == 0x14) ? 1 : -1];
typedef char DebugMenuItemPoolSize[(sizeof(DebugMenuItemPool) == 0x1CAB24) ? 1 : -1];
extern DebugMenuBulletPool *g_DebugMenuBulletPool;
extern DebugMenuItemPool *g_DebugMenuItemPool;
}
