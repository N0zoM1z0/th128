#pragma once
#include "MenuCursor.hpp"

namespace th128 {
// Sound-test menu state (allocated at 0x00443B40, 0x840 bytes).
struct SoundTestMenu
{
    unsigned char unknown000[0x30];
    int step;                   // +0x030
    MenuCursor row;             // +0x034
    MenuCursor sound;           // +0x10C

    int Update();
    int OnTick();
};

// Sound-test panel (McwSoundTest, 0x840 bytes): thirteen 0x40-byte meters.
struct SoundTestMeter
{
    float level;                // +0x00
    unsigned char unknown04[8];
    int previousCount;          // +0x0C
    int count;                  // +0x10
    float position;             // +0x14
    const float *rate;          // +0x18
    unsigned char unknown1C[0x0C];
    unsigned char active;       // +0x28
    unsigned char unknown29[0x17];
};

struct SoundTestPanel
{
    unsigned char unknown000[0x510];
    SoundTestMeter meters[13];  // +0x510

    int Update();
};

// 0x00443FF0: chain calculation callback registered for the sound-test panel.
int __fastcall SoundTestPanelOnTick(void *panel);
}
