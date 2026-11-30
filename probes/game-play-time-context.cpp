#include "../src/LowFpuWaveB.hpp"

extern "C" void __stdcall GamePlayTimeProbe(th128::LfbPlayTimeObj *a,
    th128::LfbPlayTimeObj *b) {
    a->AccumulatePlayTime();
    b->AccumulatePlayTime();
}
