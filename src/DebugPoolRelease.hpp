#pragma once

namespace th128 {
void DestroyDebugBullets();
void DestroyDebugItems();
struct DebugMenuBulletPool;
struct DebugMenuItemPool;
DebugMenuBulletPool *DeleteDebugBulletPool(DebugMenuBulletPool *pool);  // 0x00408520
DebugMenuItemPool *DeleteDebugItemPool(DebugMenuItemPool *pool);        // 0x004285D0
void DestroyLaserManager();                                             // 0x0042A130
}
