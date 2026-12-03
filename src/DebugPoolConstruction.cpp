#include "DebugPoolConstruction.hpp"
#include "DebugMenuOwnedPools.hpp"
#include "OpusWave22.hpp"
#include <string.h>

namespace th128 {
inline DebugMenuBulletPool::DebugMenuBulletPool()
{
    memset(this, 0, sizeof(*this));
    g_DebugMenuBulletPool = this;
}

int DebugMenuBulletPool::Initialize()
{
    resource = AnmManager::PreloadAnm(6, "bullet.anm");
    if (resource == 0) {
        g_GameErrorContext.Log("\x93\x47\x92\x65\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    nextBullet = entries;
    entries[2000].state = 6;
    ChainElem *calc = new ChainElem();
    calc->SetCallback(Ow22BulletCalc);
    calc->arg = this;
    calc->flags = (calc->flags & ~2u) | 1u;
    g_Chain->RegisterCalc(calc, 0x18);
    calcElement = calc;

    ChainElem *draw = new ChainElem();
    draw->SetCallback(Ow22BulletDraw);
    draw->arg = this;
    draw->flags = (draw->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(draw, 0x20);
    drawElement = draw;
    return 0;
}

DebugMenuBulletPool *CreateDebugBulletPool()
{
    DebugMenuBulletPool *pool = new DebugMenuBulletPool();
    if (pool->Initialize() != 0) {
        delete pool;
        return 0;
    }
    return pool;
}
}
