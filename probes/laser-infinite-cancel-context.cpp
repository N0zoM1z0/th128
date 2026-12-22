// The cancel slots are reached through the infinite laser vtable.
#include "../src/EnemyDeath.hpp"
#include "../src/LaserFreezeCount.hpp"
#include "../src/LaserMotherHelpers.hpp"

LmLaserMgr *g_LmLaserMgr;

extern "C" int __stdcall LaserInfiniteCancelProbe(int kind, const ZunVec3 *a, float radius)
{
    th128::LaserInfiniteCancel *laser = new th128::LaserInfiniteCancel;
    reinterpret_cast<th128::EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        kind, kind, reinterpret_cast<const CoreFloat3 *>(a));
    th128::LaserLineCancel *line = new th128::LaserLineCancel;
    return line->CancelInCircle(a, radius, kind, kind)
        + laser->CancelInCircle(a, radius, kind, kind);
}
