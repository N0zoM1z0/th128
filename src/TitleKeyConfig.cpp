#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "CleanBatchL.hpp"
#include "CoreInputCollision.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "TitleBatch1.hpp"
#include "TwoCallBatch1.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Key-configuration view of the TitleInf owner, used at 0x00448A20.
struct KeyConfigTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    unsigned char unknown2C8[8];
    AnmId keys;
    unsigned char unknown2D4[0x5748];
    short editKeys[5];
};

typedef char KeyConfigTitleTimer[(offsetof(KeyConfigTitle, timer) == 0x2B4) ? 1 : -1];
typedef char KeyConfigTitleVm[(offsetof(KeyConfigTitle, keys) == 0x2D0) ? 1 : -1];
typedef char KeyConfigTitleEdit[(offsetof(KeyConfigTitle, editKeys) == 0x5A1C) ? 1 : -1];

__forceinline TaTitleMgrExact *Manager(KeyConfigTitle *title)
{
    return reinterpret_cast<TaTitleMgrExact *>(title);
}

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

__forceinline void LoadEditKeys(KeyConfigTitle *title)
{
    title->editKeys[0] = g_Ib1InputStates[0].keyConfig.keys[0];
    title->editKeys[1] = g_Ib1InputStates[0].keyConfig.keys[1];
    title->editKeys[2] = g_Ib1InputStates[0].keyConfig.keys[2];
    title->editKeys[3] = g_Ib1InputStates[0].keyConfig.keys[3];
    title->editKeys[4] = g_Ib1InputStates[0].keyConfig.keys[4];
    Tc1UpdateDigitSprites(reinterpret_cast<Tc1MenuObj *>(title));
}
}

void __stdcall UpdateTitleKeyLabels(TitleFrameView *title); // 0x004497C0

// 0x00448A20: title mode 4, the joypad button assignment page.
int UpdateTitleMode4(TitleFrameView *owner)
{
    KeyConfigTitle *title = reinterpret_cast<KeyConfigTitle *>(owner);
    switch (title->step)
    {
    case 0:
    {
        title->cursor.count = 7;
        SetCursorValue(title->cursor, 0);
        AnmId keys = title->menuAnm->CreateVmByScript(2, NULL, 23, 0);
        title->keys = keys;
        Manager(title)->SetSubStateAndResetTimer(1);
        LoadEditKeys(title);
    }
    case 1:
        if (title->timer.current > 6)
        {
            Manager(title)->SetSubStateAndResetTimer(2);
            g_AnmManager->SetInterruptAndUpdate(title->keys, 3);
            g_AnmManager->StopVmById(title->keys, (short)(title->cursor.value + 17));
            UpdateTitleKeyLabels(owner);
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
            g_AnmManager->SetInterruptAndUpdate(title->keys, 3);
            g_AnmManager->StopVmById(title->keys, (short)(cursor->value + 7));
            UpdateTitleKeyLabels(owner);
        }
        unsigned char *buttons = CiPollJoystickRaw();
        for (int i = 0; i < 31; ++i)
        {
            if (buttons[i] & 0x80)
            {
                if (cursor->value <= 4)
                    CblSwapKey(cursor->value, i, reinterpret_cast<CblKeyConfig *>(title));
                break;
            }
        }
        if ((g_Ib1InputStates[0].pressed & 0x102) && cursor->value == 6)
        {
            LoadEditKeys(title);
            goto leave;
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            switch (cursor->value)
            {
            case 6:
                g_Ib1InputStates[0].keyConfig.keys[0] = title->editKeys[0];
                g_Ib1InputStates[0].keyConfig.keys[1] = title->editKeys[1];
                g_Ib1InputStates[0].keyConfig.keys[2] = title->editKeys[2];
                g_Ib1InputStates[0].keyConfig.keys[3] = title->editKeys[3];
                g_Ib1InputStates[0].keyConfig.keys[4] = title->editKeys[4];
                g_Tb1Cfg.keys = g_Ib1InputStates[0].keyConfig;
            leave:
                g_SoundManager.PlaySfx(9);
                g_AnmManager->StopVmById(title->keys, 6);
                Manager(title)->SetSubStateAndResetTimer(4);
                return 1;
            case 5:
                LoadEditKeys(title);
                g_SoundManager.PlaySfx(7);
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
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 3);
            title->cursor.Pop();
        }
        break;
    }
    return 1;
}
} // namespace th128
