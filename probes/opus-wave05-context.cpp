#include "../src/OpusWave05.hpp"
#include <new>

AsciiInf *g_AsciiInf = 0;
float g_ZunTimerDefaultSpeed = 1.0f;

extern "C" int __stdcall OpusWave05Probe(th128::Ow5ScoreMenu *menu, th128::Ow5ScoreMenu *menu2) {
    int acc = th128::Ow5DrawHighScoreMenu(menu);
    acc += th128::Ow5DrawHighScoreMenu(menu2);
    acc += (int)th128::Ow5AngleDiff(*(float *)menu, *(float *)menu2);
    acc += (int)th128::Ow5AngleDiff(*(float *)menu2, *(float *)menu);
    acc += ((th128::Ow5ReplayManager *)menu)->DrawSlowRate();
    acc += ((th128::Ow5ReplayManager *)menu2)->DrawSlowRate();
    new (menu) th128::Ow5MenuOwner();
    new (menu2) th128::Ow5MenuOwner();
    return acc;
}
