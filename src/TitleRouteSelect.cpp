#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "GameThreadHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave10.hpp"
#include "PauseVmCreation.hpp"
#include "ReplayInitBatch.hpp"
#include "SoundManager.hpp"
#include "Supervisor.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "TitleArchiveHelpers.hpp"
#include "TitleChildVm.hpp"
#include "ZunTimer.hpp"

struct SupervisorSceneView
{
    unsigned char unknown000[0x560];
    int nextScene; // +0x560 (0x004D33C0)
};

namespace th128 {
struct TitleFrameView;
int __stdcall RefreshTitleRouteDisplay(TitleMenuChildVms *menu);
extern int g_TitleLastRoute; // 0x004D2E44, saved route-pair index before halving

namespace {
struct RouteSelectTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    AnmId anmIds[0xE0];                          // +0x2C8, indexed by script
};

static_assert(offsetof(RouteSelectTitle, cursor) == 0x28, "route cursor offset");
static_assert(offsetof(RouteSelectTitle, timer) == 0x2B4, "route timer offset");
static_assert(offsetof(RouteSelectTitle, anmIds) == 0x2C8, "route VM IDs");

__forceinline void SetStep(RouteSelectTitle *title, int step)
{
    reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(step);
}

__forceinline void SelectRow(MenuCursor &cursor, int v)
{
    const int limit = cursor.count;
    if (limit != 0)
        cursor.value = (v >= limit) ? limit - 1 : (v < 0 ? 0 : v);
    else
        cursor.value = v;
}

__forceinline void ReleaseVm(AnmId &id)
{
    g_AnmManager->StopVmById(id, 1);
    id.id = 0;
}

__forceinline void ShowChoice(RouteSelectTitle *title)
{
    g_AnmManager->SetInterruptAndUpdate(title->anmIds[0x82], 3);
    g_AnmManager->StopVmById(title->anmIds[0x82], static_cast<short>(title->cursor.value + 7));
}
}

int UpdateTitleMode8(TitleFrameView *owner)
{
    RouteSelectTitle *title = reinterpret_cast<RouteSelectTitle *>(owner);
    TitleMenuChildVms *childVms = reinterpret_cast<TitleMenuChildVms *>(owner);
    MenuCursor *cursor;
    switch (title->step)
    {
    case 0:
    {
        if (title->anmIds[0xD6].id == 0)
        {
            AnmId header = g_AsciiStartup->resource->CreateVmByScript(24, NULL, 23, 0);
            title->anmIds[0xD6] = header;
        }
        cursor = &title->cursor;
        title->cursor.count = 4;
        SelectRow(*cursor, g_TitleLastRoute / 2);

        ReleaseVm(title->anmIds[0x82]);
        AnmId choice = title->menuAnm->CreateVmByScript(130, NULL, 23, 0);
        title->anmIds[0x82] = choice;
        ShowChoice(title);
        AnmId routeFrame = title->menuAnm->CreateVmByScript(113, NULL, 23, 0);
        title->anmIds[0x71] = routeFrame;
        AnmId display = title->menuAnm->CreateVmByScript(210, NULL, 23, 0);
        title->anmIds[0xD2] = display;
        SetStep(title, 1);
        RefreshTitleRouteDisplay(childVms);
        if (!TaScoreMgrExact::AreAll6Cleared())
            childVms->ClearChildVisible(130, 127);
        else
            childVms->ClearChildVisible(130, 128);
    }
    // Starting the page uses the same wait as an already displayed page.
    case 1:
        if (title->timer.current > 6)
            SetStep(title, 2);
        break;
    case 2:
        if (g_RibGameState.rank < 4)
        {
            cursor = &title->cursor;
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
                RefreshTitleRouteDisplay(childVms);
            }
        }
        if (g_Ib1InputStates[0].pressed & 0x102)
        {
            SetStep(title, 4);
            g_SoundManager.PlaySfx(9);
            ReleaseVm(title->anmIds[0x82]);
            break;
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            if (!TaScoreMgrExact::AreAll6Cleared() && title->cursor.value == 3)
            {
                g_SoundManager.PlaySfx(17);
                break;
            }
            EnsurePauseVm(480.0f, 392.0f);
            Ow10CreateScreenEffect(5, 32, 0, 0, 0, 69);
            g_AnmManager->StopVmById(title->anmIds[0x82], 6);
            Ow8BgmFadeOut(1.0f);
            SetStep(title, 3);
            g_SoundManager.PlaySfx(7);
            break;
        }
        break;
    case 3:
        if (title->timer.current == 14)
        {
            g_AnmManager->StopVmById(title->anmIds[0x71], 1);
            title->anmIds[0x71].id = 0;
            g_AnmManager->StopVmById(title->anmIds[0xD2], 1);
            title->anmIds[0xD2].id = 0;
            ReleaseVm(title->anmIds[0x82]);
            g_TitleLastRoute = g_RibGameState.route = title->cursor.value * 2;
            title->cursor.Push();
        }
        if (title->timer.current == 24)
        {
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 2);
            int stage;
            switch (g_RibGameState.route)
            {
            case 0: case 1: stage = 1; break;
            case 2: case 3: stage = 6; break;
            case 4: case 5: stage = 11; break;
            case 6: stage = 16; break;
            default: stage = 0; break;
            }
            g_GtCurStageInfo = &g_GtStageTable[stage];
            g_RibGameState.stageNum = stage;
            g_Sp4B4D18 = stage;
            reinterpret_cast<SupervisorSceneView &>(g_Supervisor).nextScene = 7;
            break;
        }
        break;
    case 4:
        if (title->timer.current >= 6)
        {
            g_AnmManager->StopVmById(title->anmIds[0x71], 1);
            title->anmIds[0x71].id = 0;
            g_AnmManager->StopVmById(title->anmIds[0xD2], 1);
            title->anmIds[0xD2].id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 5);
            g_TitleLastRoute = g_RibGameState.route = title->cursor.value * 2;
            title->cursor.Pop();
        }
        break;
    }
    return 1;
}
} // namespace th128
