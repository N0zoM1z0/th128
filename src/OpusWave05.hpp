#pragma once

#include <time.h>
#include "AsciiInf.hpp"
#include "MenuCursor.hpp"

namespace th128 {

#pragma pack(push, 4)
struct Ow5ScoreEntry {
    int score;              // +0x00
    char stage;             // +0x04
    char cont;              // +0x05
    char name[10];          // +0x06
    __int64 timestamp;      // +0x10
    float slowRate;         // +0x18
    int pad1c;              // +0x1C
};
struct Ow5RouteScores {
    unsigned char pad00[0x10];
    Ow5ScoreEntry entries[5][10]; // +0x10
    int clearCount;               // +0x650
    int playCounts[5];            // +0x654
    int pad668;
};
struct Ow5ScoreFile {
    unsigned char pad00[8];
    Ow5RouteScores routes[7];     // +0x08, stride 0x66C
};
#pragma pack(pop)
extern Ow5ScoreFile *g_Ow5ScoreFile;  // 0x004B8A88
extern int g_Ow5Route;                // 0x004B4D44
extern int g_Ow5Difficulty;           // 0x004B4D0C
extern const char *g_Ow5StageNames[]; // 0x004B1D50
extern const char g_Ow5KeyboardChars[]; // 0x004A3590

struct Ow5ScoreMenu {
    unsigned char pad00[0x24];
    int state;              // +0x24
    int cursor;             // +0x28
    unsigned char pad2C[0x592C - 0x2C];
    char nameBuf[12];       // +0x592C
    int nameLen;            // +0x5938
    int isViewingOnly;      // +0x593C
    int pad5940;
    int kbCursor;           // +0x5944
};

int __stdcall Ow5DrawHighScoreMenu(Ow5ScoreMenu *menu);

// ---- 0x0041EE90: signed angle difference wrapped into (-PI, PI] ----
float __stdcall Ow5AngleDiff(float a, float b);

// ---- 0x004414E0: replay slow-rate readout ----
struct Ow5ReplayManager {
    unsigned char pad000[0x10];
    int mode;                 // +0x10
    unsigned char pad014[0x3A0 - 0x14];
    unsigned char slowRate;   // +0x3A0

    int DrawSlowRate();
};
extern void *g_Ow5GameplayState; // 0x004B8954

// ---- 0x00410FA0: menu owner construction ----
struct Ow5Sub10 {
    int field04;
    int field08;
    int field0C;
    int field10;

    Ow5Sub10() : field04(0), field08(0), field0C(0), field10(0) {}
    virtual ~Ow5Sub10();
};
struct Ow5AnmVm {
    unsigned char raw[0x4FC];
    Ow5AnmVm(); // 0x004031A0
};
struct Ow5MenuOwner {
    unsigned int flags;          // +0x000
    unsigned char pad004[0x0C];
    Ow5Sub10 sub10;              // +0x010
    unsigned char pad024[0x3C - 0x24];
    MenuCursor cursor0;          // +0x03C
    MenuCursor cursor1;          // +0x114
    MenuCursor cursor2;          // +0x1EC
    unsigned char pad2C4[4];
    Ow5AnmVm vm;                 // +0x2C8

    Ow5MenuOwner();
};
extern Ow5MenuOwner *g_Ow5MenuOwner; // 0x004B893C

} // namespace th128
