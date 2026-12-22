// Dispatch through base pointers, as the laser manager does: a direct call on a
// known object lets /GL move the callee's frame alignment into the caller. The
// engine rotation context is reachable for the same reason; without it the
// slots lose their AND ESP,-8 prologue.
#include "../src/LaserSlots.hpp"
extern "C" int __stdcall EngineWave1BProbe(int a, int b);
th128::LaserHitView *volatile g_LaserSlotViews[3];
extern "C" int __stdcall LaserSlotsProbe(const ZunVec3 *center, float radius)
{
    g_LaserSlotViews[0] = new th128::LaserLineTouch();
    g_LaserSlotViews[1] = new th128::LaserCurveTouch();
    g_LaserSlotViews[2] = new th128::LaserInfiniteTouch();
    int result = EngineWave1BProbe((int)center, (int)radius);
    for (int i = 0; i < 3; ++i)
        result += g_LaserSlotViews[i]->Touches(center, radius);
    return result;
}
