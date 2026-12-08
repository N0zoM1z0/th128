// Drives the 2D viewport setter on the supervisor global like SetViewport's
// own callers, alongside the existing AsciiInfCore context.
#include "../src/AsciiInfCore.hpp"
extern "C" int __stdcall AsciiViewport2DProbe(int index)
{
    g_SupervisorMini.SetViewport2D(index);
    g_SupervisorMini.SetViewport2D(1);
    g_SupervisorMini.SetViewport(index);
    return g_SupervisorMini.currentViewportIndex;
}
