// The cancel slots are reached through the curve laser vtable.
#include "../src/AnmManager.hpp"
#include "../src/CardActivityViews.hpp"
#include "../src/EnemyDeath.hpp"
#include "../src/GeometryHits.hpp"
#include "../src/GuiLaserWave.hpp"
#include "../src/LaserFreezeCount.hpp"
#include "../src/LaserMotherHelpers.hpp"

LmLaserMgr *g_LmLaserMgr;

extern "C" int __stdcall LaserCurveCancelProbe(int kind, const ZunVec3 *a, const ZunVec3 *b,
    float radius)
{
    th128::LaserCurveCancel *curve = new th128::LaserCurveCancel;
    // The spawner is shared, so its state argument is not a constant.
    reinterpret_cast<th128::EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        kind, kind, reinterpret_cast<const CoreFloat3 *>(a));
    // A second real caller keeps the rectangle predicate's own stack frame.
    const int segmentHit = th128::HitTestRotatedRectSegment(a->x, a->y, b->x, b->y, radius,
        a->x, b->y, b->x, a->y);
    return segmentHit + curve->CancelInCircle(a, radius, kind, kind)
        + curve->CancelInBox(a, b, radius, kind, kind);
}
