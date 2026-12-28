// The cancel slots are reached through the laser vtables.
#include "../src/CardActivityViews.hpp"
#include "../src/EnemyDeath.hpp"
#include "../src/LaserFreezeCount.hpp"
#include "../src/LaserMotherHelpers.hpp"

LmLaserMgr *g_LmLaserMgr;

extern "C" int __stdcall LaserCancelProbe(int kind, const ZunVec3 *a,
    const ZunVec3 *b, float radius)
{
    th128::LaserInfiniteCancel *laser = new th128::LaserInfiniteCancel;
    reinterpret_cast<th128::EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        kind, kind, reinterpret_cast<const CoreFloat3 *>(a));
    th128::LaserLineCancel *line = new th128::LaserLineCancel;
    return laser->CancelInBox(a, b, radius, kind, kind)
        + line->CancelInBox(a, b, radius, kind, kind)
        + line->CancelInCircle(a, radius, kind, kind)
        + laser->CancelInCircle(a, radius, kind, kind);
}
