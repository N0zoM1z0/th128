#pragma once
#include "AsciiAlignedText.hpp"
#include "GuiMathHelpers.hpp"

namespace th128 {
struct AlignedEclName { const char *name; unsigned int offset; };
struct AlignedEclNames {
    unsigned char unknown[0x8C];
    AlignedEclName *entries;
};
struct AlignedScriptTest {
    unsigned char unknown00[0x30];
    int state;
    const char **files;
    int hasFiles;
    int cursor;
    unsigned char unknown40[0x114 - 0x40];
    int fileIndex;
    unsigned char unknown118[0x1EC - 0x118];
    int subIndex;
    unsigned char unknown1F0[0x2C4 - 0x1F0];
    float positionX, positionY;
    unsigned char unknown2CC[0x2D8 - 0x2CC];
    AlignedEclNames *ecl;
    int Draw();
    static int __fastcall DrawHook(void *owner);
};
struct AlignedSoundTest {
    unsigned char unknown00[0x30];
    int state;
    int cursor;
    unsigned char unknown38[0x10C - 0x38];
    int soundIndex;
    int Draw();
    static int __fastcall DrawHook(void *owner);
};
extern int g_AlignedFpsMode;
}
