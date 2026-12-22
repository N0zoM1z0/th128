// Manager-style virtual dispatch over the two beam erase slots.
#include "../src/LaserErase.hpp"
th128::LaserEffectOwner *g_LaserEffectOwner;
th128::LaserEraseView *volatile g_LaserEraseViews[2];
extern "C" int __stdcall LaserEraseProbe(int skipProtected)
{
    g_LaserEraseViews[0] = new th128::LaserLineErase();
    g_LaserEraseViews[1] = new th128::LaserInfiniteErase();
    int result = 0;
    for (int i = 0; i < 2; ++i)
        result += g_LaserEraseViews[i]->Erase(0, skipProtected);
    return result;
}
