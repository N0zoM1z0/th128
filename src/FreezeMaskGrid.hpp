#pragma once
#include "ZunMath.hpp"
#include <stddef.h>
namespace th128 {
// Partial TH128-local view, shared physically with CbjIceGrid and the area manager.
struct FreezeMaskGrid {
    unsigned char unknown000[0x65DE4];
    unsigned int bits[0x1500];
    // Width counts 32-bit source words; height counts pixel rows.
    void AddMask(const ZunVec3 *position, const unsigned int *mask, int height, int width);
    void ClearMask(const ZunVec3 *position, const unsigned int *mask, int height, int width);
};
typedef char FreezeMaskBitsOffset[(offsetof(FreezeMaskGrid, bits) == 0x65DE4) ? 1 : -1];
}
