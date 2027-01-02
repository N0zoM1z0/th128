#include "SoundTestMenu.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "SoundManager.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
typedef char SoundTestRow[(offsetof(SoundTestMenu, row) == 0x34) ? 1 : -1];
typedef char SoundTestSound[(offsetof(SoundTestMenu, sound) == 0x10C) ? 1 : -1];

namespace {
__forceinline void SetCursorValue(MenuCursor &cursor, int v)
{
    if (cursor.count != 0)
        cursor.value = (v >= cursor.count) ? cursor.count - 1 : (v < 0 ? 0 : v);
    else
        cursor.value = v;
}

__forceinline bool Held(unsigned int mask)
{
    return (g_Ib1InputStates[0].pressed & mask) || (g_Ib1InputStates[0].repeated & mask);
}
}

static __forceinline int AuditionSound(MenuCursor &sound)
{
    sound.previous = sound.value;
    if (Held(0x80))
        sound.Move(1);
    if (Held(0x40))
        sound.Move(-1);
    if (g_Ib1InputStates[0].pressed & 0x80201)
        g_SoundManager.PlaySfx(sound.value);
    if (g_Ib1InputStates[0].pressed & 0x102)
        g_SoundManager.StopSfx(sound.value);
    return 1;
}

// 0x00443690: pick a row, then audition sound effects by index.
int SoundTestMenu::Update()
{
    switch (step)
    {
    case 0:
        SetCursorValue(row, 0);
        row.count = 2;
        row.wraps = 1;
        SetCursorValue(sound, 0);
        sound.count = 76;
        sound.wraps = 1;
        step = 1;
    case 1:
        row.previous = row.value;
        if (Held(0x20))
            row.Move(1);
        if (Held(0x10))
            row.Move(-1);
        switch (row.value)
        {
        case 0:
            return AuditionSound(sound);
        case 1:
            if (!(g_Ib1InputStates[0].pressed & 0x80201))
                return 1;
            g_Sp4D33C0 = (~(g_Sp4D33F8 >> 13) & 1U) | 2U;
            return 1;
        }
        return 1;
    default:
        return 1;
    }
}

// 0x004438F0: chain calculation callback registered for the sound-test menu.
int SoundTestMenu::OnTick()
{
    return Update();
}

typedef char SoundTestMeters[(offsetof(SoundTestPanel, meters) == 0x510) ? 1 : -1];
typedef char SoundTestMeterSize[(sizeof(SoundTestMeter) == 0x40) ? 1 : -1];


// 0x00443C00: advance the thirteen sound-test meters.
int SoundTestPanel::Update()
{
    SoundTestMeter *meter = meters;
    for (int i = 13; i != 0; --i, ++meter)
    {
        if (meter->active == 0)
            continue;
        meter->level -= g_TimeScale * 0.5;
        meter->previousCount = meter->count;
        if (*meter->rate > (double)0.99f && *meter->rate < 1.01f)
        {
            meter->position += 1.0f;
            meter->count++;
        }
        else
        {
            meter->position = meter->position + *meter->rate;
            meter->count = (int)meter->position;
        }
        if (meter->count > 60)
            meter->active = 0;
    }
    return 1;
}

// 0x00443FF0: chain calculation callback registered for the sound-test panel.
int __fastcall SoundTestPanelOnTick(void *panel)
{
    return static_cast<SoundTestPanel *>(panel)->Update();
}
} // namespace th128
