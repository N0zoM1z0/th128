#pragma once

#include "OpusWave23.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"

namespace th128 {

struct MotherAsciiState {
    unsigned char unknown0000[0x1C894];
    AnmResource *resource;
    unsigned char unknown1C898[4];
    AnmId pauseVm;
};

struct MotherDrawState {
    unsigned char unknown000[0x518];
    AnmId vm;
    AnmResource *resource;
    int stateA;
    int stateB;
    int frameCount;

    int Draw();
};

extern MotherAsciiState *g_MotherAsciiState;

} // namespace th128
