#pragma once

#include "LowFpuWaveB.hpp"
#include "LaserMotherHelpers.hpp"
#include "ZunMath.hpp"
#include <string.h>

namespace th128 {

// Zero-initialised per-type laser state block (0x354 bytes at +0x5C0).
struct Ow20LaserState {
    unsigned char data[0x354];

    Ow20LaserState() { memset(this, 0, sizeof(*this)); }
};

struct Ow20InfiniteState {
    unsigned char unknown00[0x2C];
    float speed;
    unsigned char unknown30[0x374 - 0x30];

    Ow20InfiniteState() {
        memset(this, 0, sizeof(*this));
        speed = 8.0f;
    }
};

struct Ow20AnmVm {
    unsigned char raw[0x4E8];

    Ow20AnmVm(); // 0x004031A0
};

// ---- 0x0042A5A0 / 0x0042A5E0 / 0x0042A500: laser subclass constructors ----
struct Ow20LaserOneVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    float previousWidth;   // +0xDFC
    float stripLengths[512]; // +0xE00
    float stripOffsets[512]; // +0x1600

    Ow20LaserOneVm();
    virtual ~Ow20LaserOneVm();
};
struct Ow20CurveSample {
    ZunVec3 position;
    ZunVec3 velocity;
    float angle;
    float speed;
};
typedef char Ow20CurveSampleSize[sizeof(Ow20CurveSample) == 0x20 ? 1 : -1];

struct Ow20LaserTwoVm : LfbLaserBase {
    Ow20LaserState state;   // +0x5C0
    Ow20AnmVm vm0;          // +0x914
    Ow20AnmVm vm1;          // +0xDFC
    Ow20CurveSample *samples; // +0x12E4
    void *vertices;           // +0x12E8
    LmCurveNode intervals;    // +0x12EC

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

struct Ow20LaserInfinite : LfbLaserBase {
    Ow20InfiniteState state; // +0x5C0..+0x933
    unsigned int unknown934;
    Ow20AnmVm vm0;          // +0x938
    Ow20AnmVm vm1;          // +0xE20

    Ow20LaserInfinite();
    virtual ~Ow20LaserInfinite();
};
typedef char Ow20LaserOneVmSize[sizeof(Ow20LaserOneVm) == 0x1E00 ? 1 : -1];
typedef char Ow20LaserTwoVmSize[sizeof(Ow20LaserTwoVm) == 0x1328 ? 1 : -1];
typedef char Ow20LaserThreeVmSize[sizeof(Ow20LaserThreeVm) == 0x17CC ? 1 : -1];
typedef char Ow20LaserInfiniteSize[sizeof(Ow20LaserInfinite) == 0x1308 ? 1 : -1];

} // namespace th128
