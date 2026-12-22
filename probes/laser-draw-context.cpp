// Manager-style virtual dispatch over the laser draw slot.
#include "../src/LaserDraw.hpp"
th128::LaserLineDraw *volatile g_LaserLineDrawView;
extern "C" int __stdcall LaserDrawProbe()
{
    g_LaserLineDrawView = new th128::LaserLineDraw();
    return g_LaserLineDrawView->Draw();
}
