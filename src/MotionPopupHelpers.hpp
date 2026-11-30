#pragma once
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

namespace th128 {
struct NumericPopupEntry {
    unsigned char digits[12];
    ZunVec3 position;
    int style;
    ZunTimer timer;
    unsigned char unknown30[8];
    unsigned char active, digitCount;
    unsigned char unknown3A[6];
};
struct NumericPopupManager {
    unsigned char unknown00[0x14];
    int nextEntry;
    unsigned char unknown18[0x500 - 0x18];
    NumericPopupEntry entries[10];
};
extern NumericPopupManager *g_NumericPopupManager;
void __stdcall ShowNumericPopup(const ZunVec3 *position, int value, int style);

struct TimedBulletMove {
    unsigned char unknown000[0x9D8];
    ZunVec3 position;
    unsigned char unknown9E4[0xA20 - 0x9E4];
    unsigned int flags;
    unsigned char unknownA24[0xFE4 - 0xA24];
    ZunTimer timer;
    unsigned char unknownFF8[0x100C - 0xFF8];
    ZunVec3 movement;
    int duration;
    int MoveAndResetTimer();
};
}
