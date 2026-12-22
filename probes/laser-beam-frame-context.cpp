// The update slot is reached through the beam laser vtable.
#include "../src/LaserBeamFrame.hpp"

extern "C" int __stdcall LaserBeamFrameProbe(int)
{
    th128::LaserBeamFrame *laser = new th128::LaserBeamFrame;
    return laser->Update();
}
