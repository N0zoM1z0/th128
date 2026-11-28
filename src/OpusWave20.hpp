#pragma once

#include "LowFpuWaveB.hpp"
#include <string.h>

namespace th128 {

// Zero-initialised per-type laser state block (0x354 bytes at +0x5C0).
struct Ow20LaserState {
    unsigned char data[0x354];

    Ow20LaserState() { memset(this, 0, sizeof(*this)); }
};

struct Ow20AnmVm {
    unsigned char raw[0x4E8];

    Ow20AnmVm(); // 0x004031A0
};

// ---- 0x0042A5A0 / 0x0042A5E0 / 0x0042A500: laser subclass constructors ----
struct Ow20LaserOneVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914

    Ow20LaserOneVm();
    virtual ~Ow20LaserOneVm();
};
struct Ow20LaserTwoVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    Ow20AnmVm vm1;          // +0xDFC

    Ow20LaserTwoVm();
    virtual ~Ow20LaserTwoVm();
};
struct Ow20LaserThreeVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    Ow20AnmVm vm1;          // +0xDFC
    Ow20AnmVm vm2;          // +0x12E4

    Ow20LaserThreeVm();
    virtual ~Ow20LaserThreeVm();
};

} // namespace th128
