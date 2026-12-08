#pragma once
#include "AnmVm.hpp"

namespace th128 {
// Constructed layout of the 0x840-byte sound-test panel (SoundTestPanel in
// SoundTestMenu.hpp is the update view). The panel's VM sits at +0x18; the
// thirteen 0x40-byte meters begin at +0x500, each with a ZunTimer at +0x1C.
struct SoundTestMeterSlot
{
    unsigned char unknown00[0x1C];
    ZunTimer timer;                     // +0x1C (flags +0x2C)
    unsigned char unknown30[0x10];

    SoundTestMeterSlot();               // 0x00443960
};

struct SoundTestPanelState
{
    unsigned int flags;                 // +0x000
    unsigned char unknown004[0x14];
    AnmVm vm;                           // +0x018
    SoundTestMeterSlot meters[13];      // +0x500

    SoundTestPanelState();              // 0x00443920
};

extern SoundTestPanelState *g_SoundTestPanelState;  // 0x004B8A90
}
