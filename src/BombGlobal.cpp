#include "BombGlobal.hpp"
#include "GuiCoreWave.hpp"

void DestroyBombGlobal()
{
    th128::GcwEnemyFlagMgr *bomb = th128::g_GcwEnemyFlagMgr;
    if (bomb != 0)
    {
        bomb->Cleanup();
        delete bomb;
    }
}
