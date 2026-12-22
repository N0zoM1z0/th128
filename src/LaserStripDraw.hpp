#pragma once

#include "AnmVm.hpp"
#include "ZunMath.hpp"

namespace th128 {
// Draw slot of the strip-shredded beam laser (the 0x1E00-byte kind).
struct LaserStripDraw {
    virtual int Draw();                         // 0x004327F0

    unsigned char unknown004[0x50 - 4];
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    unsigned char unknown06C[0x70 - 0x6C];
    float width;                                // +0x70
    unsigned char unknown074[0x5BC - 0x74];
    unsigned int color;                         // +0x5BC
    unsigned char unknown5C0[0x5F0 - 0x5C0];
    float bodyOffset;                           // +0x5F0
    unsigned char unknown5F4[0x914 - 0x5F4];
    AnmVm body;                                 // +0x914
    unsigned char unknownDFC[0xE00 - 0xDFC];
    float stripLengths[512];                    // +0xE00
    float stripOffsets[512];                    // +0x1600
};
}
