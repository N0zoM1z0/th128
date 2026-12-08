// The existing GuiCoreWave context plus the enemy flag manager deletion.
#include "../src/GuiCoreWave.hpp"
namespace th128 { GcwEnemyFlagMgr *DeleteEnemyFlagManager(GcwEnemyFlagMgr *flags); }
extern "C" int __stdcall GuiCoreWaveProbe(int selector, int arg);
extern "C" int __stdcall GuiCoreWaveReleaseProbe(th128::GcwEnemyFlagMgr *flags, int a)
{
    th128::DeleteEnemyFlagManager(flags);
    return GuiCoreWaveProbe(a, (int)flags);
}
