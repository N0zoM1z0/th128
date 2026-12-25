#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "EffectBitmapHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayManagerLifetime.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "UpdateTimer.hpp"
#include "ZeroCallMedium9.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>
#include <string.h>

namespace th128 {
struct TitleFrameView;
void CreateTitleMenuVm(TitleFrameView *owner, int script);   // 0x00444DE0

struct NameEntryScore
{
    char unknown00[6];
    char name[0x1A];                             // +0x06
};
struct NameEntryRoute
{
    unsigned char unknown000[0x10];
    NameEntryScore entries[5][10];               // +0x10
    unsigned char unknown650[0x66C - 0x650];
};
struct NameEntryScoreFile
{
    unsigned char unknown000[8];
    NameEntryRoute routes[8];                    // +0x0008
    unsigned char unknown3368[0x3374 - 0x3368];
    char lastName[12];                           // +0x3374
};

namespace {
// Name-entry view of the TitleInf owner, used at 0x0044D560.
struct NameEntryTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    AnmId anmIds[0x1599];                        // +0x2C8, indexed by script
    char name[12];                               // +0x592C
    int nameLength;                              // +0x5938
    int nameDone;                                // +0x593C
    int unknown5940;
    MenuCursor letters;                          // +0x5944, 13 columns
};
typedef char NameEntryNameOffset[(offsetof(NameEntryTitle, name) == 0x592C) ? 1 : -1];
typedef char NameEntryLetterOffset[(offsetof(NameEntryTitle, letters) == 0x5944) ? 1 : -1];

__forceinline void SetStep(NameEntryTitle *title, int step)
{
    reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(step);
}

__forceinline void CreateMenuVm(NameEntryTitle *title, int script)
{
    AnmId id = title->menuAnm->CreateVmByScript(script, NULL, 23, 0);
    title->anmIds[script] = id;
}

__forceinline EffCursorMini &CursorClamp(MenuCursor &cursor)
{
    return reinterpret_cast<EffCursorMini &>(cursor);
}

__forceinline void ClampCursor(MenuCursor &cursor, int selection)
{
    if (cursor.count != 0)
        cursor.value = (selection >= cursor.count) ? cursor.count - 1 : (selection < 0 ? 0 : selection);
    else
        cursor.value = selection;
}

__forceinline bool Held(unsigned char button)
{
    return (reinterpret_cast<const unsigned char &>(g_Ib1InputStates[0].pressed) & button) ||
        (reinterpret_cast<const unsigned char &>(g_Ib1InputStates[0].repeated) & button);
}

// The letter grid is 13 columns wide and wraps inside each row.
__forceinline void ReadNameDirections(MenuCursor &cursor)
{
    cursor.previous = cursor.value;
    if (Held(0x10))
        cursor.Move(-13);
    if (Held(0x20))
        cursor.Move(13);
    if (Held(0x40))
    {
        const int selected = cursor.value;
        if (selected % 13 != 0)
            cursor.Move(-1);
        else
            cursor.Move(12);
    }
    if (Held(0x80))
    {
        const int selected = cursor.value;
        if (selected % 13 != 12)
            cursor.Move(1);
        else
            cursor.Move(-12);
    }
    if (cursor.previous != cursor.value)
        g_SoundManager.PlaySfx(10);
}

__forceinline void Stop(AnmId &id)
{
    g_AnmManager->StopVmById(id, 1);
    id.id = 0;
}
}

extern NameEntryScoreFile *g_NameEntryScoreFile;      // 0x004B8A88
extern const char g_TitleNameLetters[];              // 0x004A3590, "ABC...&*   "
extern void *g_TitleStageInfo;                       // 0x004B8A98
extern char g_TitleStageInfoRecord[];                // 0x004B1A30

// 0x0044D560: title mode 14, entering a name for a new high score.
int UpdateTitleMode14(TitleFrameView *owner)
{
    NameEntryTitle *title = reinterpret_cast<NameEntryTitle *>(owner);
    switch (title->step)
    {
    case 0:
        title->cursor.count = 30;
        Ow8PlayBgmFile(0, "bgm/th128_08.wav");
        Ow8BgmPlayHeard(0, 9);
        if (g_RibGameState.stageNum != 23)
            goto setup;
        CreateTitleMenuVm(owner, 0xD3);
        SetStep(title, 4);
    case 4:
        if ((g_Ib1InputStates[0].pressed & 0x80303) == 0)
            break;
        Stop(title->anmIds[0xD3]);
        SetStep(title, 1);
    setup:
        if (title->anmIds[0xD6].id == 0)
        {
            AnmId header = g_AsciiStartup->resource->CreateVmByScript(24, NULL, 23, 0);
            title->anmIds[0xD6] = header;
        }
        CreateMenuVm(title, 0x6F);
        SetStep(title, 1);
        CreateMenuVm(title, g_RibGameState.route + 0x84);
        CreateMenuVm(title, g_RibGameState.rank + 0x8D);
        if (g_AnmManager->GetVmById(title->anmIds[0x61]) == 0)
        {
            AnmId frame = title->menuAnm->CreateVmByScript(0x61, NULL, 23, 0);
            title->anmIds[0x61] = frame;
            g_AnmManager->SetInterruptAndUpdate(frame, 3);
        }
        {
            void *table = &g_NameEntryScoreFile->routes[g_RibGameState.route];
            const int place = Zc9InsertScoreEntry(static_cast<Zc9ScoreTable *>(table));
            g_TitleStageInfo = g_TitleStageInfoRecord;
            g_RibGameState.stageNum = 0;
            *reinterpret_cast<int *>(g_RibGameState.pad58) = 0;
            if (place >= 0)
            {
                SetUpdateTimerCurrent(&title->timer, 0);
                title->cursor.wraps = 1;
                CursorClamp(title->cursor).ClampSet(place);
                ClampCursor(title->letters, 0);
                title->letters.wraps = 1;
                title->letters.count = 91;
                strcpy(title->name, g_NameEntryScoreFile->lastName);
                if (strcmp(title->name, "        ") != 0)
                    title->letters.Move(-1);
                int length = 8;
                while (length > 0 && title->name[length - 1] == ' ')
                    --length;
                title->nameLength = length;
                title->nameDone = 0;
            }
            else
            {
                ClampCursor(title->cursor, -1);
                title->nameDone = 1;
            }
        }
    case 1:
        if (title->timer.current > 6)
            SetStep(title, 2);
        break;
    case 2:
        if (title->nameDone == 0)
        {
            ReadNameDirections(title->letters);
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            if (title->nameDone == 0)
            {
                const int letter = title->letters.value;
                if (letter < 88)
                {
                    if (title->nameLength < 8)
                    {
                        title->name[title->nameLength] = g_TitleNameLetters[letter];
                        ++title->nameLength;
                        if (title->nameLength >= 8)
                            CursorClamp(title->letters).ClampSet(90);
                    }
                    else
                        title->name[title->nameLength - 1] = g_TitleNameLetters[letter];
                }
                else if (letter == 88)
                {
                    if (title->nameLength < 8)
                    {
                        title->name[title->nameLength] = ' ';
                        ++title->nameLength;
                        if (title->nameLength >= 8)
                            CursorClamp(title->letters).ClampSet(90);
                    }
                    else
                        title->name[title->nameLength - 1] = ' ';
                }
                else if (letter == 89)
                {
                    if (title->nameLength == 0)
                        break;
                    --title->nameLength;
                    title->name[title->nameLength] = ' ';
                }
                else if (letter == 90)
                {
                    strcpy(g_NameEntryScoreFile->routes[g_RibGameState.route]
                            .entries[g_RibGameState.rank][title->cursor.value].name,
                        title->name);
                    strcpy(g_NameEntryScoreFile->lastName, title->name);
                    SetStep(title, 3);
                }
            }
            else
                SetStep(title, 3);
            g_SoundManager.PlaySfx(7);
        }
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            if (title->nameDone == 0)
            {
                if (title->nameLength == 0)
                    break;
                g_SoundManager.PlaySfx(9);
                --title->nameLength;
                title->name[title->nameLength] = ' ';
            }
            else
            {
                SetStep(title, 3);
                g_SoundManager.PlaySfx(7);
            }
        }
        break;
    case 3:
        if (title->timer.current >= 6)
        {
            Stop(title->anmIds[0x6F]);
            Stop(title->anmIds[g_RibGameState.route + 0x84]);
            Stop(title->anmIds[g_RibGameState.rank + 0x8D]);
            if (g_RibGameState.field68 > 0)
            {
                Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
                Ow8PlayBgmFile(0, "bgm/th128_07.wav");
                Ow8BgmPlayHeard(0, 0);
                ReleaseReplayManager(reinterpret_cast<ReplayManagerView *>(g_RibReplayMgr));
            }
            else
                Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 15);
        }
        break;
    }
    return 1;
}
}
