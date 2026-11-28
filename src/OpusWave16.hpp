#pragma once

#include "Rng.hpp"

namespace th128 {

extern Rng g_Ow16Rng; // 0x004D2AE0

inline float Ow16RandSigned() {
    return (float)((float)g_Ow16Rng.GetU32() * (2.0 / 4294967296.0) - 1.0);
}

unsigned int __stdcall Ow16RandBelow(Rng *rng, unsigned int n); // 0x004575A0
float Ow16RandAngle();                                          // 0x00410D00
struct Ow16Spinner {
    unsigned char pad00[0x70];
    float spin; // +0x70
};
int __fastcall Ow16RandomizeSpin(void *owner, Ow16Spinner *spinner, int arg); // 0x00440640

} // namespace th128
