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
}
