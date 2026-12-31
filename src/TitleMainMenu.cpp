#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "EffectBitmapHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "TitleChildVm.hpp"
#include "UpdateTimer.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>

namespace th128 {
struct TitleFrameView;
extern int g_TitleDifficulty;

namespace {
struct MainMenuTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    AnmResource *backgroundAnm;
    int mode;
    int previousMode;
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    AnmId anmIds[0xE0];
    unsigned char unknown648[0x8C];
    AnmId background;
    unsigned char unknown6D8[0x5BCC - 0x6D8];
    unsigned int startupFlags;
};
static_assert(offsetof(MainMenuTitle, cursor) == 0x28, "main menu cursor");
static_assert(offsetof(MainMenuTitle, timer) == 0x2B4, "main menu timer");
static_assert(offsetof(MainMenuTitle, anmIds) == 0x2C8, "main menu ANM IDs");
static_assert(offsetof(MainMenuTitle, background) == 0x6D4, "main menu background ID");
static_assert(offsetof(MainMenuTitle, startupFlags) == 0x5BCC, "title startup flags");

__forceinline TaTitleMgrExact *Manager(MainMenuTitle *title)
{
    return reinterpret_cast<TaTitleMgrExact *>(title);
}

__forceinline void ResetMainMenuStep(MainMenuTitle *title, int step)
{
    title->step = step;
    title->timer.Initialize();
    title->timer.currentF = 0.0f;
    title->timer.current = 0;
    title->timer.previous = -1;
}

__forceinline AnmVm *GetVmOrClear(AnmId &id)
{
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm == 0)
        id.id = 0;
    return vm;
}

// These paths expand the same world/UI lookup as AnmManager::GetVmById.
__forceinline AnmVm *FindMainMenuVm(AnmId id)
{
    if (id.id == 0)
        return 0;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next)
        if (node->vm->id == id.id)
            return node->vm;
    for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next)
        if (node->vm->id == id.id)
            return node->vm;
    return 0;
}

__forceinline void JumpMenuChild(MainMenuTitle *title, int script, short frame)
{
    AnmVm *root = FindMainMenuVm(title->anmIds[0]);
    if (root == 0)
        title->anmIds[0].id = 0;
    AnmVm *child = Ow6FindChild(root, script);
    if (child->stopCallback != 0)
        child->stopCallback(child, frame);
    child->currentFrame = frame;
    child->Update();
}

__forceinline void PublishConfirmFrame(AnmVm *vm, short frame)
{
    if (vm->stopCallback != 0)
        vm->stopCallback(vm, frame);
    vm->currentFrame = frame;
}

// Different callers expand the later-row work or keep it out of line.
template <bool inlineLaterRows>
__forceinline void RefreshMainMenuRows(MainMenuTitle *title, TitleMenuChildVms *menu)
{
    int row = 0;
    for (; row < title->cursor.value; ++row)
    {
        menu->SetChildFrame(0, row + 3, 30);
        menu->SetChildFrame(0, row + 10, 30);
    }
    for (++row; row < 7; ++row)
    {
        if (inlineLaterRows)
        {
            JumpMenuChild(title, row + 3, 31);
            JumpMenuChild(title, row + 10, 31);
        }
        else
        {
            menu->SetChildFrame(0, row + 3, 31);
            menu->SetChildFrame(0, row + 10, 31);
        }
    }
}
}

// 0x00444DE0: the script number is also the destination ANM slot.
__declspec(noinline) void CreateTitleMenuVm(TitleFrameView *owner, int script)
{
    MainMenuTitle *title = reinterpret_cast<MainMenuTitle *>(owner);
    AnmId id = title->menuAnm->CreateVmByScript(script, NULL, 23, 0);
    title->anmIds[script] = id;
}

// Reuse either live entrance VM before creating its fallback.
static __forceinline ZunTimer &EnsureMainMenuEntranceClock(TitleFrameView *owner, MainMenuTitle &title)
{
    AnmManager *manager = g_AnmManager;
    if (manager->GetVmById(title.anmIds[0x65]) != 0)
        return title.timer;
    if (manager->GetVmById(title.anmIds[0x66]) != 0)
        return title.timer;
    CreateTitleMenuVm(owner, 0x66);
    return title.timer;
}

// 0x00445E50: title mode 1, from startup through the chosen page handoff.
int UpdateTitleMode1(TitleFrameView *owner)
{
    MainMenuTitle *title = reinterpret_cast<MainMenuTitle *>(owner);
    TitleMenuChildVms *menu = reinterpret_cast<TitleMenuChildVms *>(owner);
    Ow1ModeOwner *modeOwner = reinterpret_cast<Ow1ModeOwner *>(owner);

    switch (title->step)
    {
    case 0:
        title->cursor.count = 7;
        Manager(title)->SetSubStateAndResetTimer(1);
        if (title->anmIds[0xD6].id == 0)
        {
            const AnmId header = g_AsciiStartup->resource->CreateVmByScript(24, NULL, 23, 0);
            title->anmIds[0xD6] = header;
        }
        if ((title->startupFlags & 2U) != 0)
        {
            const AnmId logo = title->menuAnm->CreateVmByScript(0x61, NULL, 23, 0);
            title->anmIds[0x61] = logo;
            AnmId &entranceSlot = title->anmIds[0x65];
            const AnmId entrance = title->menuAnm->CreateVmByScript(0x65, NULL, 23, 0);
            entranceSlot = entrance;
            title->startupFlags &= ~2U;
        }
        else
        {
            if (g_AnmManager->GetVmById(title->anmIds[0x61]) == 0)
            {
                CreateTitleMenuVm(owner, 0x61);
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 2);
            }
            if (title->previousMode != 3 && title->previousMode != 16)
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 2);
            SetUpdateTimerCurrent(&EnsureMainMenuEntranceClock(owner, *title), 60);
        }
        // The first step falls through to the entrance animation.
    case 1:
        if (title->timer.current == 60)
        {
            const AnmId rows = title->menuAnm->CreateVmByScript(0, NULL, 23, 0);
            title->anmIds[0] = rows;
            AnmId &backgroundSlot = title->background;
            if (GetVmOrClear(backgroundSlot) == NULL)
            {
                const AnmId background = title->backgroundAnm->CreateVmByScript(0, NULL, 23, 0);
                backgroundSlot = background;
            }
            RefreshMainMenuRows<false>(title, menu);
        }
        if (title->timer.current > 70)
        {
            ResetMainMenuStep(title, 2);
            const AnmId &root = title->anmIds[0];
            g_AnmManager->SetInterruptAndUpdate(root, 3);
            g_AnmManager->StopVmById(title->anmIds[0], (short)(title->cursor.value + 17));
            RefreshMainMenuRows<true>(title, menu);
        }
        break;
    case 2:
    {
        MenuCursor *cursor = &title->cursor;
        cursor->previous = cursor->value;
        if ((g_Ib1InputStates[0].pressed & 0x10) || (g_Ib1InputStates[0].repeated & 0x10))
            cursor->Move(-1);
        if ((g_Ib1InputStates[0].pressed & 0x20) || (g_Ib1InputStates[0].repeated & 0x20))
            cursor->Move(1);
        if (cursor->previous != cursor->value)
        {
            g_SoundManager.PlaySfx(10);
            g_AnmManager->SetInterruptAndUpdate(title->anmIds[0], 3);
            g_AnmManager->StopVmById(title->anmIds[0], (short)(cursor->value + 7));
            RefreshMainMenuRows<false>(title, menu);
        }
        if ((g_Ib1InputStates[0].pressed & 0x102) != 0)
        {
            if (cursor->value == 6)
                goto leave;
            g_SoundManager.PlaySfx(9);
            const int count = cursor->count;
            if (count != 0)
                cursor->value = (6 >= count) ? count - 1 : 6;
            else
                cursor->value = 6;
            g_AnmManager->SetInterruptAndUpdate(title->anmIds[0], 3);
            g_AnmManager->StopVmById(title->anmIds[0], (short)(cursor->value + 7));
            RefreshMainMenuRows<true>(title, menu);
        }
        if ((g_Ib1InputStates[0].pressed & 0x80201) != 0)
        {
            AnmVm *root = FindMainMenuVm(title->anmIds[0]);
            if (root != 0)
            {
                PublishConfirmFrame(root, 6);
                if (root->childNode.previous == 0)
                {
                    for (AnmVmListNode *node = root->childNode.next; node != 0; node = node->next)
                        PublishConfirmFrame(node->vm, 6);
                }
            }
            switch (cursor->value)
            {
            case 0:
            case 1:
            case 2:
                g_SoundManager.PlaySfx(7);
                g_AnmManager->StopVmById(title->anmIds[0x65], 1);
                title->anmIds[0x65].id = 0;
                g_AnmManager->StopVmById(title->anmIds[0x66], 1);
                title->anmIds[0x66].id = 0;
                {
                    const AnmId &background = title->background;
                    g_AnmManager->StopVmById(background, 1);
                }
                Manager(title)->SetSubStateAndResetTimer(4);
                break;
            case 3:
                g_SoundManager.PlaySfx(7);
                g_AnmManager->StopVmById(title->anmIds[0x65], 1);
                title->anmIds[0x65].id = 0;
                g_AnmManager->StopVmById(title->anmIds[0x66], 1);
                title->anmIds[0x66].id = 0;
                {
                    const AnmId &background = title->background;
                    g_AnmManager->StopVmById(background, 1);
                }
                Manager(title)->SetSubStateAndResetTimer(4);
                g_SoundManager.PlaySfx(7);
                break;
            case 4:
                g_SoundManager.PlaySfx(7);
                Manager(title)->SetSubStateAndResetTimer(4);
                break;
            case 5:
                g_SoundManager.PlaySfx(7);
                g_AnmManager->StopVmById(title->anmIds[0x65], 1);
                title->anmIds[0x65].id = 0;
                g_AnmManager->StopVmById(title->anmIds[0x66], 1);
                title->anmIds[0x66].id = 0;
                Manager(title)->SetSubStateAndResetTimer(4);
                break;
            case 6:
                goto leave;
            }
        }
        break;
    leave:
        g_SoundManager.PlaySfx(9);
        ResetMainMenuStep(title, 4);
        break;
    }
    case 3:
        break;
    case 4:
        if (title->timer.current >= 20)
        {
            switch (title->cursor.value)
            {
            case 0:
            {
                g_RibGameState.flags &= ~0x10U;
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 3);
                Ow1SetMode(modeOwner, 5);
                title->cursor.Push();
                const int difficulty = g_TitleDifficulty;
                reinterpret_cast<EffCursorMini *>(&title->cursor)->ClampSet(difficulty);
                g_RibGameState.rank = difficulty;
                break;
            }
            case 1:
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 3);
                Ow1SetMode(modeOwner, 11);
                title->cursor.Push();
                break;
            case 2:
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 3);
                Ow1SetMode(modeOwner, 10);
                title->cursor.Push();
                break;
            case 3:
                g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 3);
                Ow1SetMode(modeOwner, 13);
                title->cursor.Push();
                break;
            case 4:
                Ow1SetMode(modeOwner, 3);
                title->cursor.Push();
                break;
            case 5:
                Ow1SetMode(modeOwner, 16);
                break;
            case 6:
                Ow1SetMode(modeOwner, 2);
                break;
            }
        }
        break;
    }
    return 1;
}
} // namespace th128
