#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "ChainCallbackAdapters.hpp"
#include "GameThreadHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave10.hpp"
#include "PauseVmCreation.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayManagerLifetime.hpp"
#include "SoundManager.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "ThreadInf.hpp"
#include "TitleArchiveHelpers.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>
#include <string.h>

namespace th128 {
struct TitleFrameView;
extern char g_TitleReplayPath[]; // 0x004B8958
extern int g_TitleStartupRoute;  // 0x004D2E30
extern int g_TitleReplayIndex;   // 0x004D2E34

struct TitleReplaySelectState
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0xC];
    int step;
    MenuCursor row;
    unsigned char unknown100[0xD8];
    MenuCursor page;
    unsigned char unknown2B0[4];
    ZunTimer timer;
    AnmId anmIds[0xE0];
    unsigned char unknown648[0x5A28 - 0x648];
    int field5A28;
    int selectedSlot;
    int selectedStage;
    ReplayManagerView *slots[100];
    unsigned char unknown5BC4[8];
    unsigned int replayFlags;
    ThreadInf loader;
};

static_assert(offsetof(TitleReplaySelectState, row) == 0x28, "replay row cursor offset");
static_assert(offsetof(TitleReplaySelectState, page) == 0x1D8, "replay page cursor offset");
static_assert(offsetof(TitleReplaySelectState, timer) == 0x2B4, "replay timer offset");
static_assert(offsetof(TitleReplaySelectState, anmIds) == 0x2C8, "replay ANM slot base");
static_assert(offsetof(TitleReplaySelectState, slots) == 0x5A34, "replay manager slots");
static_assert(offsetof(TitleReplaySelectState, loader) == 0x5BD0, "replay loader offset");

// 0x00444DE0: the script number doubles as the destination ANM slot.
__declspec(noinline) void CreateTitleMenuVm(TitleReplaySelectState *title, int script)
{
    AnmId id = title->menuAnm->CreateVm(NULL, script, 23, 0);
    title->anmIds[script] = id;
}

namespace {
__forceinline void SetStep(TitleReplaySelectState *title, int step)
{
    reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(step);
}

__forceinline void ClampSelection(MenuCursor &cursor, int value)
{
    int limit = cursor.count;
    if (limit != 0)
    {
        if (value >= limit)
        {
            cursor.value = limit - 1;
            return;
        }
        value = value < 0 ? 0 : value;
    }
    cursor.value = value;
}

__forceinline const RibReplayMgr *Playback(const ReplayManagerView *slot)
{
    return reinterpret_cast<const RibReplayMgr *>(slot);
}
}

// 0x0044B680: list selection, stage selection, and replay handoff.
int __stdcall UpdateTitleMode11(TitleFrameView *owner)
{
    TitleReplaySelectState *title = reinterpret_cast<TitleReplaySelectState *>(owner);
    switch (title->step)
    {
    case 0:
    {
        const int saved = g_TitleReplayIndex;
        title->row.count = 25;
        ClampSelection(title->row, saved % 25);
        title->page.count = 3;
        ClampSelection(title->page, saved / 25);
        title->page.wraps = 1;
        g_TitleReplayIndex = 0;

        if (title->anmIds[0xD6].id == 0)
        {
            AnmId header = g_AsciiStartup->resource->CreateVm(NULL, 24, 23, 0);
            title->anmIds[0xD6] = header;
        }
        AnmId panel = title->menuAnm->CreateVm(NULL, 0x6C, 23, 0);
        title->anmIds[0x6C] = panel;
        SetStep(title, 1);
        memset(title->slots, 0, sizeof(title->slots));
        title->replayFlags &= ~0xCU;
        title->field5A28 = 0;
        // The original worker entry ignores the argument, like the title boot worker.
        title->loader.Start(reinterpret_cast<ThreadStartRoutine>(&TitleMode11Draw), title);
        if (g_AnmManager->GetVmById(title->anmIds[0x61]) == NULL)
        {
            CreateTitleMenuVm(title, 0x61);
            g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x61], 3);
        }
    }
    case 1:
        if (title->timer.current > 6)
        {
            SetStep(title, 2);
            return 1;
        }
        break;
    case 2:
    {
        MenuCursor &row = title->row;
        row.previous = row.value;
        title->page.previous = title->page.value;
        if ((g_Ib1InputStates[0].pressed & 0x10) || (g_Ib1InputStates[0].repeated & 0x10))
            row.Move(-1);
        if ((g_Ib1InputStates[0].pressed & 0x20) || (g_Ib1InputStates[0].repeated & 0x20))
            row.Move(1);
        if ((g_Ib1InputStates[0].pressed & 0x40) || (g_Ib1InputStates[0].repeated & 0x40))
            title->page.Move(-1);
        if ((g_Ib1InputStates[0].pressed & 0x80) || (g_Ib1InputStates[0].repeated & 0x80))
            title->page.Move(1);
        if (title->page.previous != title->page.value)
            g_SoundManager.PlaySfx(10);
        if (row.previous != row.value)
            g_SoundManager.PlaySfx(10);

        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            SetStep(title, 5);
            g_SoundManager.PlaySfx(9);
            title->replayFlags |= 4U;
            return 1;
        }
        if ((g_Ib1InputStates[0].pressed & 0x80201) && title->slots[title->page.value * 25 + row.value] != NULL)
        {
            SetStep(title, 4);
            title->selectedSlot = title->page.value * 25 + row.value;
            row.Push();
            g_SoundManager.PlaySfx(7);
            title->row.count = 3;
            ClampSelection(row, 0);

            const RibReplayMgr *replay = Playback(title->slots[title->selectedSlot]);
            const int route = replay->dataHeader->route;
            const RibStageHeader *stage;
            switch (route)
            {
            case 0: case 1: stage = replay->slots[1].stageHeader; break;
            case 2: case 3: stage = replay->slots[6].stageHeader; break;
            case 4: case 5: stage = replay->slots[11].stageHeader; break;
            case 6: stage = replay->slots[16].stageHeader; break;
            default: stage = replay->slots[0].stageHeader; break;
            }
            if (stage == NULL)
                row.disabled[row.disabledCount++] = 0;
            if (route < 6)
            {
                replay = Playback(title->slots[title->selectedSlot]);
                switch (route)
                {
                case 0: stage = replay->slots[2].stageHeader; break;
                case 1: stage = replay->slots[4].stageHeader; break;
                case 2: stage = replay->slots[7].stageHeader; break;
                case 3: stage = replay->slots[9].stageHeader; break;
                case 4: stage = replay->slots[12].stageHeader; break;
                case 5: stage = replay->slots[14].stageHeader; break;
                case 6: stage = replay->slots[16].stageHeader; break;
                default: stage = replay->slots[0].stageHeader; break;
                }
                if (stage == NULL)
                    row.disabled[row.disabledCount++] = 1;

                replay = Playback(title->slots[title->selectedSlot]);
                switch (route)
                {
                case 0: stage = replay->slots[3].stageHeader; break;
                case 1: stage = replay->slots[5].stageHeader; break;
                case 2: stage = replay->slots[8].stageHeader; break;
                case 3: stage = replay->slots[10].stageHeader; break;
                case 4: stage = replay->slots[13].stageHeader; break;
                case 5: stage = replay->slots[15].stageHeader; break;
                case 6: stage = replay->slots[16].stageHeader; break;
                default: stage = replay->slots[0].stageHeader; break;
                }
                if (stage == NULL)
                    row.disabled[row.disabledCount++] = 2;
            }
            else
                title->row.count = 1;
            row.Move(-1);
            row.Move(1);
            return 1;
        }
        break;
    }
    case 4:
        if (title->timer.current > 14)
        {
            MenuCursor &row = title->row;
            row.previous = row.value;
            if ((g_Ib1InputStates[0].pressed & 0x10) || (g_Ib1InputStates[0].repeated & 0x10))
                row.Move(-1);
            if ((g_Ib1InputStates[0].pressed & 0x20) || (g_Ib1InputStates[0].repeated & 0x20))
                row.Move(1);
            if (row.previous != row.value)
                g_SoundManager.PlaySfx(10);
            if (g_Ib1InputStates[0].pressed & 0x102)
            {
                row.Pop();
                row.count = 25;
                row.disabledCount = 0;
                SetStep(title, 2);
                g_SoundManager.PlaySfx(9);
                return 1;
            }
            if (g_Ib1InputStates[0].pressed & 0x80201)
            {
                title->selectedStage = row.value;
                SetStep(title, 3);
                title->replayFlags |= 4U;
                return 1;
            }
        }
        break;
    case 3:
        if (title->timer.current == 2)
        {
            Ow10CreateScreenEffect(5, 32, 0, 0, 0, 50);
            EnsurePauseVm(480.0f, 392.0f);
        }
        if (title->timer.current >= 32 && (title->replayFlags & 8U))
        {
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 2);
            const RibDataHeader *header = Playback(title->slots[title->selectedSlot])->dataHeader;
            const int stage = TaRouteStageToIndexSwitch(header->route, title->selectedStage);
            g_GtCurStageInfo = &g_GtStageTable[stage];
            g_RibGameState.stageNum = stage;
            g_Sp4B4D18 = stage;
            Ow8BgmFadeOut(6.0f);
            g_Sp4D33C0 = 13;

            // ReplayManagerView's cached filename starts at +0x3B4.
            const char *src = reinterpret_cast<const char *>(title->slots[title->selectedSlot]) + 0x3B4;
            char *dst = g_TitleReplayPath;
            char ch;
            do
            {
                ch = *src++;
                *dst++ = ch;
            } while (ch != '\0');
            g_RibGameState.route = header->route;
            g_RibGameState.rank = header->rank;
            g_TitleStartupRoute = 2;
            g_TitleReplayIndex = title->selectedSlot;
            return 1;
        }
        break;
    case 5:
        if (title->timer.current >= 6 && (title->replayFlags & 8U))
        {
            ReplayManagerView **slot = title->slots;
            int remaining = 100;
            do
            {
                delete *slot++;
            } while (--remaining != 0);
            memset(title->slots, 0, sizeof(title->slots));
            g_AnmManager->StopVmById(title->anmIds[0x6C], 1);
            title->anmIds[0x6C].id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
            title->row.Pop();
        }
        break;
    }
    return 1;
}
} // namespace th128
