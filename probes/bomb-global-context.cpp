#include "../src/BombGlobal.hpp"
#include "../src/GuiCoreWave.hpp"

namespace th128 { GcwEnemyFlagMgr *g_GcwEnemyFlagMgr; }

extern "C" void __stdcall BombGlobalProbe()
{
    DestroyBombGlobal();
}
