#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "PlayerReplayHelpers.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "TitleBatch1.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Options-page view of the TitleInf owner, used at 0x00446950.
struct OptionsTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    unsigned char unknown2C8[4];
    AnmId options;
};

typedef char OptionsTitleTimer[(offsetof(OptionsTitle, timer) == 0x2B4) ? 1 : -1];
typedef char OptionsTitleVm[(offsetof(OptionsTitle, options) == 0x2CC) ? 1 : -1];

__forceinline TaTitleMgrExact *Manager(OptionsTitle *title)
{
    return reinterpret_cast<TaTitleMgrExact *>(title);
}

__forceinline int SetCursorValue(MenuCursor &cursor, int v)
{
    int limit = cursor.count;
    if (limit != 0)
    {
        if (v >= limit)
            return cursor.value = --limit;
        return cursor.value = (v < 0 ? 0 : v);
    }
    return cursor.value = v;
}

__forceinline void UpdateVolume(OptionsTitle *title)
{
    Tb1UpdateOptionsVolume(reinterpret_cast<Tb1MenuObj *>(title));
}

__forceinline bool Held(unsigned int mask)
{
    return (g_Ib1InputStates[0].pressed & mask) || (g_Ib1InputStates[0].repeated & mask);
}
}

void __stdcall UpdateTitleOptionLabels(TitleFrameView *title); // 0x00446CB0

// 0x00446950: title mode 3, the option page (BGM and SE volume, defaults, exit).
int UpdateTitleMode3(TitleFrameView *owner)
{
    OptionsTitle *title = reinterpret_cast<OptionsTitle *>(owner);
    switch (title->step)
    {
    case 0:
    {
        title->cursor.count = 5;
        SetCursorValue(title->cursor, 0);
        AnmId options = title->menuAnm->CreateVm(NULL, 1, 23, 0);
        title->options = options;
        UpdateVolume(title);
        Manager(title)->SetSubStateAndResetTimer(1);
    }
    case 1:
        if (title->timer.current > 6)
        {
            Manager(title)->SetSubStateAndResetTimer(2);
            g_AnmManager->SetInterruptAndUpdate(title->options, 3);
            g_AnmManager->StopVmById(title->options, (short)(title->cursor.value + 17));
            UpdateTitleOptionLabels(owner);
        }
        break;
    case 2:
    {
        MenuCursor *cursor = &title->cursor;
        cursor->previous = cursor->value;
        if (Held(0x10))
            cursor->Move(-1);
        if (Held(0x20))
            cursor->Move(1);
        if (cursor->previous != cursor->value)
        {
            g_SoundManager.PlaySfx(10);
            g_AnmManager->SetInterruptAndUpdate(title->options, 3);
            g_AnmManager->StopVmById(title->options, (short)(cursor->value + 7));
            UpdateTitleOptionLabels(owner);
        }
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            if (cursor->value == 4)
                goto leave;
            g_SoundManager.PlaySfx(9);
            SetCursorValue(*cursor, 4);
            g_AnmManager->SetInterruptAndUpdate(title->options, 3);
            g_AnmManager->StopVmById(title->options, (short)(cursor->value + 7));
            UpdateTitleOptionLabels(owner);
            return 1;
        }
        if (cursor->value == 1 && reinterpret_cast<PrTimer *>(&title->timer)->IsTickMultiple(60))
            g_SoundManager.PlaySfx(2);
        if (Held(0x40))
        {
            switch (cursor->value)
            {
            case 0:
                if (g_Tb1Cfg.bgmVol < 5)
                    g_Tb1Cfg.bgmVol = 0;
                else
                    g_Tb1Cfg.bgmVol -= 5;
                UpdateVolume(title);
                break;
            case 1:
                if (g_Tb1Cfg.seVol < 5)
                    g_Tb1Cfg.seVol = 0;
                else
                    g_Tb1Cfg.seVol -= 5;
                UpdateVolume(title);
                break;
            }
        }
        if (Held(0x80))
        {
            switch (cursor->value)
            {
            case 0:
                g_Tb1Cfg.bgmVol += 5;
                if (g_Tb1Cfg.bgmVol > 100)
                    g_Tb1Cfg.bgmVol = 100;
                UpdateVolume(title);
                break;
            case 1:
                g_Tb1Cfg.seVol += 5;
                if (g_Tb1Cfg.seVol > 100)
                    g_Tb1Cfg.seVol = 100;
                UpdateVolume(title);
                break;
            }
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            switch (cursor->value)
            {
            case 2:
                g_AnmManager->StopVmById(title->options, 6);
                g_SoundManager.PlaySfx(7);
                Manager(title)->SetSubStateAndResetTimer(4);
                return 1;
            case 3:
                g_Tb1Cfg.bgmVol = 100;
                g_Tb1Cfg.seVol = 80;
                g_Tb1Cfg.field2a = 0;
                UpdateVolume(title);
                g_SoundManager.PlaySfx(7);
                return 1;
            case 4:
            leave:
                g_AnmManager->StopVmById(title->options, 6);
                g_SoundManager.PlaySfx(9);
                Manager(title)->SetSubStateAndResetTimer(4);
                return 1;
            }
        }
        break;
    }
    case 3:
        break;
    case 4:
        if (title->timer.current >= 10)
        {
            switch (title->cursor.value)
            {
            case 2:
                Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 4);
                title->cursor.Push();
                return 1;
            case 4:
                Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
                title->cursor.Pop();
                return 1;
            }
        }
        break;
    }
    return 1;
}
} // namespace th128
