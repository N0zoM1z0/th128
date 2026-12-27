// Slot 10 is reached through the laser vtables.
#include "../src/LaserFreezeCount.hpp"
#include "../src/AnmManager.hpp"
#include "../src/LaserMotherHelpers.hpp"
#include "../src/EngineWave1B.hpp"

namespace th128 { struct FreezeEnemyMgr; }
th128::FreezeEnemyMgr *g_FreezeEnemyMgr;
AnmManager *g_AnmManager;
LmLaserMgr *g_LmLaserMgr;

// The hit tests have callers outside this family and keep their own frames.
void *g_HitTests[2] = {(void *)&th128::Ew1bPointInRotatedRect,
    (void *)&th128::Ew1bCircleIntersectsRotatedRect};

// The managers are assigned outside this family.
extern "C" int __stdcall LaserFreezeCountProbe(int kind, const ZunVec3 *a, const ZunVec3 *b,
    float angle, int *out, th128::FreezeEnemyMgr *enemies, AnmManager *animations,
    LmLaserMgr *lasers)
{
    g_FreezeEnemyMgr = enemies;
    g_AnmManager = animations;
    g_LmLaserMgr = lasers;
    th128::LaserLineFreeze *line = new th128::LaserLineFreeze;
    th128::LaserCurveFreeze *curve = new th128::LaserCurveFreeze;
    th128::LaserInfiniteFreeze *infinite = new th128::LaserInfiniteFreeze;
    return line->CountInBox(a, b, angle, kind, kind, out)
        + curve->CountInBox(a, b, angle, kind, kind, out)
        + infinite->CountInBox(a, b, angle, kind, kind, out);
}
