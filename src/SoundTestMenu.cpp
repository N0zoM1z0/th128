#include "SoundTestMenu.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "SoundManager.hpp"
#include "SupervisorPauseHelpers.hpp"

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
            sound.previous = sound.value;
            if (Held(0x80))
                sound.Move(1);
            if (Held(0x40))
                sound.Move(-1);
            if (g_Ib1InputStates[0].pressed & 0x80201)
                g_SoundManager.PlaySfx(sound.value);
            if (g_Ib1InputStates[0].pressed & 0x102)
            {
                g_SoundManager.StopSfx(sound.value);
                return 1;
            }
            break;
        case 1:
            if (g_Ib1InputStates[0].pressed & 0x80201)
                g_Sp4D33C0 = (~(g_Sp4D33F8 >> 13) & 1U) | 2U;
            break;
        }
        break;
    }
    return 1;
}

// 0x004438F0: chain calculation callback registered for the sound-test menu.
int SoundTestMenu::OnTick()
{
    return Update();
}
} // namespace th128
