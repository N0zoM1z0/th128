#include "ScoreNameEntry.hpp"

#include <stddef.h>
#include <string.h>

namespace th128 {
struct ScoreRankTable;

struct ScoreNameFile
{
    unsigned char unknown0000[8];
    unsigned char rankTables[6][0x66C];  // +0x0008, one per difficulty route
    unsigned char unknown2690[0x3374 - 0x2690];
    char defaultName[12];                // +0x3374
};

typedef char ScoreNameEntryName[(offsetof(ScoreNameEntry, name) == 0x2CC) ? 1 : -1];
typedef char ScoreNameEntryRejected[(offsetof(ScoreNameEntry, rejected) == 0x1F8) ? 1 : -1];

extern ScoreNameFile *g_ScoreNameFile;       // 0x004B8A88
extern int g_ScoreNameRoute;                 // 0x004B4D44
extern int g_ScoreNameGameMode;              // 0x004B4D14
extern int g_ScoreNameGameModeShown;         // 0x004B4D18
extern const char **g_ScoreNameStageNames;   // 0x004B8A98
extern const char *g_ScoreNameExtraStages[]; // 0x004B1DC8
extern const char *g_ScoreNameNormalStages[];// 0x004B1CB0
int __stdcall InsertScoreNameEntry(void *table); // 0x004362B0

namespace {
__forceinline void SetCursorValue(MenuCursor &cursor, int v)
{
    if (cursor.count != 0)
        cursor.value = (v >= cursor.count) ? cursor.count - 1 : (v < 0 ? 0 : v);
    else
        cursor.value = v;
}
}

// 0x00438360: insert the current score and prepare the name-entry cursors.
void ScoreNameEntry::BeginEntry()
{
    if (g_ScoreNameGameMode == 16 && extraMode != 0)
    {
        g_ScoreNameStageNames = g_ScoreNameExtraStages;
        g_ScoreNameGameMode = 23;
        g_ScoreNameGameModeShown = 23;
    }
    void *table = g_ScoreNameFile->rankTables[g_ScoreNameRoute];
    int rank = InsertScoreNameEntry(table);
    if (g_ScoreNameGameMode == 16 && extraMode != 0)
    {
        g_ScoreNameStageNames = g_ScoreNameNormalStages;
        g_ScoreNameGameMode = 16;
        g_ScoreNameGameModeShown = 16;
    }
    if (rank >= 0)
    {
        rankCursor.count = 25;
        rankCursor.wraps = 1;
        SetCursorValue(rankCursor, rank);
        SetCursorValue(charCursor, 0);
        charCursor.count = 91;
        charCursor.wraps = 1;
        strcpy(name, g_ScoreNameFile->defaultName);
        nameLength = 0;
        if (strcmp(name, "        ") != 0)
            charCursor.Move(-1);
        int length;
        for (length = 8; length > 0; length--)
        {
            if (name[length - 1] != ' ')
                break;
        }
        nameLength = length;
        rejected = 0;
    }
    else
    {
        rejected = 1;
    }
}
} // namespace th128
