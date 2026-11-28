#pragma once

#include "Rng.hpp"
#include "ZunTimer.hpp"
#include "ZunMath.hpp"

namespace th128 {

extern Rng g_Ow17Rng; // 0x004D2AE0

union Ow17Color {
    unsigned int argb;
    unsigned char bytes[4];
};

// Extra state (0xD8 bytes) of the ring effects started by 0x00412830 / 0x00412B50.
struct Ow17RingEffectData {
    float x;                    // +0x00
    float y;                    // +0x04
    unsigned char pad08[0x80 - 0x08];
    Ow17Color colors[16];       // +0x80
    float angle;                // +0xC0
    ZunTimer timer;             // +0xC4
};

struct Ow17AnmVm {
    unsigned char pad000[0x20];
    int scriptState;            // +0x020
    unsigned char pad024[0x464 - 0x24];
    ZunVec3 position;           // +0x464
    unsigned char pad470[0x4AC - 0x470];
    void *extraData;            // +0x4AC
};

int __fastcall Ow17StartRingEffectRed(Ow17AnmVm *vm, const ZunVec3 *position);   // 0x00412830
int __fastcall Ow17StartRingEffectGreen(Ow17AnmVm *vm, const ZunVec3 *position); // 0x00412B50

} // namespace th128
