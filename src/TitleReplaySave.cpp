#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "EffectBitmapHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave02.hpp"
#include "OpusWave03.hpp"
#include "ReplayFile.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayManagerLifetime.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "UpdateTimer.hpp"
#include "ZunTimer.hpp"

#include <new>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Replay-save view of the TitleInf owner, used at 0x0044DF00.
struct ReplaySaveTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;                           // +0x28, the replay slot
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    AnmId anmIds[0x1599];                        // +0x2C8, indexed by script
    ReplayPlayerName name;                       // +0x592C
    int nameLength;                              // +0x5938
    int unknown593C;
    int unknown5940;
    MenuCursor letters;                          // +0x5944, 13 columns
    unsigned char unknown5A1C[0x5A2C - 0x5A1C];
    int selectedSlot;                            // +0x5A2C
    int unknown5A30;
    ReplayManagerView *replays[100];             // +0x5A34
};
typedef char ReplaySaveSlotOffset[(offsetof(ReplaySaveTitle, replays) == 0x5A34) ? 1 : -1];

__forceinline void SetStep(ReplaySaveTitle *title, int step)
{
    reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(step);
}

__forceinline void CreateMenuVm(ReplaySaveTitle *title, int script)
{
    AnmId id = title->menuAnm->CreateVmByScript(script, NULL, 23, 0);
    title->anmIds[script] = id;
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
}

extern const char g_TitleNameLetters[];              // 0x004A3590
extern ReplayManagerView *g_ReplayManager;           // 0x004B8A84

// 0x0044DF00: title mode 15, saving the finished game's replay.
int UpdateTitleMode15(TitleFrameView *owner)
{
    ReplaySaveTitle *title = reinterpret_cast<ReplaySaveTitle *>(owner);
    char path[64];
    switch (title->step)
    {
    case 0:
        title->cursor.count = 25;
        title->cursor.wraps = 1;
        ClampCursor(title->cursor, 0);
        Ow2StampReplayStage(1);
        for (int slot = 1; slot <= 25; ++slot)
        {
            sprintf(path, "th128_%.2d.rpy", slot);
            title->replays[slot - 1] = LoadReplaySlot(path);
        }
        if (g_AnmManager->GetVmById(title->anmIds[0x61]) == 0)
        {
            AnmId frame = title->menuAnm->CreateVmByScript(0x61, NULL, 23, 0);
            title->anmIds[0x61] = frame;
            g_AnmManager->SetInterruptAndUpdate(frame, 3);
        }
        CreateMenuVm(title, 0x70);
        SetStep(title, 1);
    case 1:
        if (title->timer.current > 6)
            SetStep(title, 2);
        break;
    case 2:
        title->cursor.previous = title->cursor.value;
        if (Held(0x10))
            title->cursor.Move(-1);
        if (Held(0x20))
            title->cursor.Move(1);
        if (title->cursor.previous != title->cursor.value)
            g_SoundManager.PlaySfx(10);
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            SetStep(title, 4);
            g_SoundManager.PlaySfx(9);
        }
        else if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            title->selectedSlot = title->cursor.value;
            ClampCursor(title->letters, 0);
            title->letters.count = 91;
            title->letters.wraps = 1;
            Ow2StampReplayStage(1);
            strcpy(title->name.text, g_Ow3ScoreFile->defaultName);
            title->nameLength = 0;
            if (strcmp(title->name.text, "        ") != 0)
                title->letters.Move(-1);
            int length = 8;
            while (length > 0 && title->name.text[length - 1] == ' ')
                --length;
            title->nameLength = length;
            g_SoundManager.PlaySfx(7);
            SetStep(title, 3);
        }
        break;
    case 3:
        ReadNameDirections(title->letters);
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            const int letter = title->letters.value;
            if (letter < 88)
            {
                if (title->nameLength < 8)
                {
                    title->name.text[title->nameLength] = g_TitleNameLetters[letter];
                    ++title->nameLength;
                    if (title->nameLength >= 8)
                        reinterpret_cast<EffCursorMini &>(title->letters).ClampSet(90);
                }
                else
                    title->name.text[title->nameLength - 1] = g_TitleNameLetters[letter];
            }
            else if (letter == 88)
            {
                if (title->nameLength < 8)
                {
                    title->name.text[title->nameLength] = ' ';
                    ++title->nameLength;
                    if (title->nameLength >= 8)
                        reinterpret_cast<EffCursorMini &>(title->letters).ClampSet(90);
                }
                else
                    title->name.text[title->nameLength - 1] = ' ';
            }
            else if (letter == 89)
            {
                if (title->nameLength == 0)
                    break;
                --title->nameLength;
                title->name.text[title->nameLength] = ' ';
            }
            else if (letter == 90)
            {
                g_SoundManager.PlaySfx(18);
                sprintf(path, "th128_%.2d.rpy", title->cursor.value + 1);
                ReleaseReplayManager(title->replays[title->cursor.value]);
                title->name.SaveReplay(path, 0);
                const int slot = title->cursor.value;
                title->replays[slot] = LoadReplaySlot(path);
                strcpy(g_Ow3ScoreFile->defaultName, title->name.text);
                SetStep(title, 2);
            }
            g_SoundManager.PlaySfx(7);
        }
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            if (title->nameLength == 0)
                SetStep(title, 2);
            else
            {
                g_SoundManager.PlaySfx(9);
                --title->nameLength;
                title->name.text[title->nameLength] = ' ';
            }
        }
        break;
    case 4:
        if (title->timer.current >= 6)
        {
            g_AnmManager->StopVmById(title->anmIds[0x70], 1);
            title->anmIds[0x70].id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
            title->cursor.Pop();
            ReplayManagerView *const current = g_ReplayManager;
            if (current != 0)
                delete current;
            Ow8PlayBgmFile(0, "bgm/th128_07.wav");
            Ow8BgmPlayHeard(0, 0);
            for (int slot = 0; slot < 25; ++slot)
            {
                ReplayManagerView *const replay = title->replays[slot];
                delete replay;
            }
            memset(title->replays, 0, sizeof(title->replays));
        }
        break;
    }
    return 1;
}
}
