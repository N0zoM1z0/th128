// Both functions are reached through registers; the probe supplies a caller.
#include "../src/EnemyFrame.hpp"
#include "../src/LaserSweep.hpp"

th128::LaserSweepMgr *g_LaserSweepMgr;

extern "C" int __stdcall LaserSweepProbe(const th128::LaserSweepSource *source)
{
    return th128::LaserSweepUpdate(source);
}
