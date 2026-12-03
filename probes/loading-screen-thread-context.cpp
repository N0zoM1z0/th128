#include "LoadingScreenThread.hpp"

extern "C" void __stdcall LoadingScreenThreadProbe(th128::LoadingScreenThreadView *screen)
{
    screen->StopLoader();
}
