#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Difficulty-select view of the TitleInf owner, used at 0x00449CE0.
struct DifficultySelectTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    unsigned char unknown2C8[0x1A4];
    AnmId frame;
    unsigned char unknown470[0x5C];
    AnmId choice;
    unsigned char unknown4D0[0x150];
    AnmId header;
};

typedef char DifficultySelectTimer[(offsetof(DifficultySelectTitle, timer) == 0x2B4) ? 1 : -1];
typedef char DifficultySelectFrame[(offsetof(DifficultySelectTitle, frame) == 0x46C) ? 1 : -1];
typedef char DifficultySelectChoice[(offsetof(DifficultySelectTitle, choice) == 0x4CC) ? 1 : -1];
typedef char DifficultySelectHeader[(offsetof(DifficultySelectTitle, header) == 0x620) ? 1 : -1];

__forceinline TaTitleMgrExact *Manager(DifficultySelectTitle *title)
{
    return reinterpret_cast<TaTitleMgrExact *>(title);
}

__forceinline void ShowChoice(DifficultySelectTitle *title)
{
    g_AnmManager->SetInterruptAndUpdate(title->choice, 3);
    g_AnmManager->StopVmById(title->choice, (short)(title->cursor.value + 7));
}
}

extern int g_TitleDifficulty;

int UpdateTitleMode5(TitleFrameView *owner)
{
    DifficultySelectTitle *title = reinterpret_cast<DifficultySelectTitle *>(owner);
    switch (title->step)
    {
    case 0:
        if (title->header.id == 0)
        {
            AnmId header = g_AsciiStartup->resource->CreateVm(NULL, 24, 23, 0);
            title->header = header;
        }
        title->cursor.count = 4;
        g_RibGameState.rank = g_TitleDifficulty;
        g_AnmManager->StopVmById(title->choice, 1);
        title->choice.id = 0;
        {
            AnmId choice = title->menuAnm->CreateVm(NULL, 129, 23, 0);
            title->choice = choice;
        }
        ShowChoice(title);
        {
            AnmId frame = title->menuAnm->CreateVm(NULL, 105, 23, 0);
            title->frame = frame;
        }
        Manager(title)->SetSubStateAndResetTimer(1);
    case 1:
        if (title->timer.current > 6)
            Manager(title)->SetSubStateAndResetTimer(2);
        break;
    case 2:
        if (g_RibGameState.rank < 4)
        {
            MenuCursor *cursor = &title->cursor;
            cursor->previous = cursor->value;
            if ((g_Ib1InputStates[0].pressed & 0x10) || (g_Ib1InputStates[0].repeated & 0x10))
                cursor->Move(-1);
            if ((g_Ib1InputStates[0].pressed & 0x20) || (g_Ib1InputStates[0].repeated & 0x20))
                cursor->Move(1);
            if ((g_Ib1InputStates[0].pressed & 0x40) || (g_Ib1InputStates[0].repeated & 0x40))
                cursor->Move(-1);
            if ((g_Ib1InputStates[0].pressed & 0x80) || (g_Ib1InputStates[0].repeated & 0x80))
                cursor->Move(1);
            if (cursor->previous != cursor->value)
            {
                g_SoundManager.PlaySfx(10);
                ShowChoice(title);
            }
        }
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            Manager(title)->SetSubStateAndResetTimer(4);
            g_SoundManager.PlaySfx(9);
            g_AnmManager->StopVmById(title->choice, 1);
            title->choice.id = 0;
            return 1;
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            g_AnmManager->StopVmById(title->choice, 6);
            Manager(title)->SetSubStateAndResetTimer(3);
            g_SoundManager.PlaySfx(7);
            return 1;
        }
        break;
    case 3:
        if (title->timer.current == 14)
        {
            g_AnmManager->StopVmById(title->frame, 1);
            title->frame.id = 0;
            g_AnmManager->StopVmById(title->choice, 1);
            title->choice.id = 0;
            g_RibGameState.rank = title->cursor.value;
            g_TitleDifficulty = title->cursor.value;
            title->cursor.Push();
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 8);
        }
        break;
    case 4:
        if (title->timer.current >= 6)
        {
            g_AnmManager->StopVmById(title->frame, 1);
            title->frame.id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
            g_RibGameState.rank = title->cursor.value;
            g_TitleDifficulty = title->cursor.value;
            title->cursor.Pop();
        }
        break;
    }
    return 1;
}
} // namespace th128
