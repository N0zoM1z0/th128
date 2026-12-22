#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiStartup.hpp"
#include "EffectBitmapHelpers.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave02.hpp"
#include "ReplayFile.hpp"
#include "ReplayInitBatch.hpp"
#include "ReplayManagerLifetime.hpp"
#include "SoundManager.hpp"
#include "TitleArchiveHelpers.hpp"
#include "UpdateTimer.hpp"
#include "ZunTimer.hpp"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

namespace th128 {
struct TitleFrameView;

namespace {
// Notice-page view of the TitleInf owner.
struct NoticeTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;                        // +0x14
    AnmResource *noticeAnm;                      // +0x18
    unsigned char unknown01C[0x08];
    int step;                                    // +0x24
    MenuCursor cursor;                           // +0x28
    unsigned char unknown100[0x1B4];
    ZunTimer timer;                              // +0x2B4
    AnmId anmIds[0x104];                         // +0x2C8, indexed by script
};
typedef char NoticeTitleTimer[(offsetof(NoticeTitle, anmIds) == 0x2C8) ? 1 : -1];

__forceinline void SetStep(NoticeTitle *title, int step)
{
    reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(step);
}

__forceinline void CreateNoticeVm(NoticeTitle *title, AnmResource *resource, int script,
    int slot)
{
    const AnmId id = resource->CreateVmByScript(script, NULL, 23, 0);
    title->anmIds[slot] = id;
}

__forceinline void SetCursor(MenuCursor &cursor, int index)
{
    if (!cursor.count)
        cursor.value = index;
    else if (index >= cursor.count)
        cursor.value = cursor.count - 1;
    else if (index < 0)
        cursor.value = 0;
    else
        cursor.value = index;
}
}

// 0x00445D00: a title page that shows one picture until a button is pressed.
int __stdcall UpdateTitleNoticePage(TitleFrameView *owner)
{
    NoticeTitle *const title = reinterpret_cast<NoticeTitle *>(owner);
    switch (title->step)
    {
    case 0:
        if (g_AnmManager->GetVmById(title->anmIds[0x61]) == 0)
        {
            CreateNoticeVm(title, title->menuAnm, 0x61, 0x61);
            CreateNoticeVm(title, title->menuAnm, 0x65, 0x65);
            CreateNoticeVm(title, title->noticeAnm, 0, 0x103);
        }
        SetStep(title, 1);
        SetCursor(title->cursor, 0);
    case 1:
        if (title->timer.current > 10)
            SetStep(title, 2);
        break;
    case 2:
        if (g_Ib1InputStates[0].pressed & 0x80303)
        {
            g_AnmManager->StopVmById(title->anmIds[0x65], 6);
            SetStep(title, 4);
            g_SoundManager.PlaySfx(14);
            g_AnmManager->StopVmById(title->anmIds[0x103], 1);
        }
        break;
    case 4:
        if (title->timer.current >= 30)
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
        break;
    }
    return 1;
}
}
