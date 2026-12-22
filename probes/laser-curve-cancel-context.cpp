// The cancel slots are reached through the curve laser vtable.
#include "../src/AnmManager.hpp"
#include "../src/CardActivityViews.hpp"
#include "../src/EnemyDeath.hpp"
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
    return curve->CancelInCircle(a, radius, kind, kind)
        + curve->CancelInBox(a, b, radius, kind, kind);
}
