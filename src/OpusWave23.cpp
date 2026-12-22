#include "OpusWave23.hpp"

namespace th128 {

int __stdcall Ow23MotherInit(Ow23Mother *mother) {
    mother->calcElem = g_Chain->CreateAndRegisterCalc(Ow23MotherCalc, mother, 3);
    mother->drawElem = g_Chain->CreateAndRegisterDraw(Ow23MotherDraw, mother, 0x3C);
    mother->thread.Start(reinterpret_cast<ThreadStartRoutine>(Ow23MotherThread), mother);
    return 0;
}

} // namespace th128
