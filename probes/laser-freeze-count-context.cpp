// Slot 10 is reached through the laser vtables.
#include "../src/LaserFreezeCount.hpp"
#include "../src/AnmManager.hpp"
#include "../src/LaserMotherHelpers.hpp"

namespace th128 { struct FreezeEnemyMgr; }
th128::FreezeEnemyMgr *g_FreezeEnemyMgr;
AnmManager *g_AnmManager;
LmLaserMgr *g_LmLaserMgr;

extern "C" int __stdcall LaserFreezeCountProbe(int kind, const ZunVec3 *a, const ZunVec3 *b,
    float angle, int *out)
{
    th128::LaserLineFreeze *line = new th128::LaserLineFreeze;
    th128::LaserCurveFreeze *curve = new th128::LaserCurveFreeze;
    th128::LaserInfiniteFreeze *infinite = new th128::LaserInfiniteFreeze;
    return line->CountInBox(a, b, angle, kind, kind, out)
        + curve->CountInBox(a, b, angle, kind, kind, out)
        + infinite->CountInBox(a, b, angle, kind, kind, out);
}
