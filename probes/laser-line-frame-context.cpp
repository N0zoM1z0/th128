#include "../src/OpusWave20.hpp"

extern "C" int __stdcall LaserLineFrameProbe(th128::Ow20LaserThreeVm *line)
{
    return line->Ow20LaserThreeVm::Slot04();
}
