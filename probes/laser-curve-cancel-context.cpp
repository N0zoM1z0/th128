// The cancel slots are reached through the curve laser vtable.
#include "../src/LaserFreezeCount.hpp"
#include "../src/LaserMotherHelpers.hpp"
#include "../src/EnemyDeath.hpp"

LmLaserMgr *g_LmLaserMgr;

extern "C" int __stdcall LaserCurveCancelProbe(int kind, const ZunVec3 *a, float radius)
{
    th128::LaserCurveCancel *curve = new th128::LaserCurveCancel;
    // The spawner is shared, so its state argument is not a constant.
    reinterpret_cast<th128::EnemyWorldAnimationResource *>(g_LmLaserMgr->pad5F4)->Create(
        kind, kind, reinterpret_cast<const CoreFloat3 *>(a));
    return curve->CancelInCircle(a, radius, kind, kind);
}
