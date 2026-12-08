#pragma once
#include "MenuCursor.hpp"

namespace th128 {
// High-score name entry state shared by the result and replay-save screens.
struct ScoreNameEntry
{
    unsigned char unknown000[0x38];
    MenuCursor rankCursor;      // +0x038
    MenuCursor charCursor;      // +0x110
    unsigned char unknown1E8[8];
    int nameLength;             // +0x1F0
    int extraMode;              // +0x1F4
    int rejected;               // +0x1F8
    unsigned char unknown1FC[0x2CC - 0x1FC];
    char name[12];              // +0x2CC

    void BeginEntry();
};
}
