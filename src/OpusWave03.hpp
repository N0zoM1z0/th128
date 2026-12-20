#pragma once

#include <stddef.h>

namespace th128 {

// Score-file prefix used by the dialogue and pause/result menus.
struct Ow3ScoreFile {
    unsigned char header[8];
    unsigned char rankTables[8][0x66C];
    unsigned char statusHeader[0xC];
    char defaultName[12];
};
static_assert(offsetof(Ow3ScoreFile, rankTables) == 8, "score route offset");
static_assert(offsetof(Ow3ScoreFile, defaultName) == 0x3374, "default score name offset");

extern Ow3ScoreFile *g_Ow3ScoreFile;  // 0x004B8A88
extern int g_Ow3GameModeShown;        // 0x004B4D18
extern void *g_Ow3ExtraStageNames[];  // 0x004B1DC8

} // namespace th128
