#include "AnmManager.hpp"
#include "Chain.hpp"
#include "CleanBatchE.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave13.hpp"
#include "ReplayInitBatch.hpp"
#include "GameThreadHelpers.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "ZunTimer.hpp"
#include <new>
#include <string.h>

namespace th128 {
// TitleInf frame view at 0x00445770; the other views in this subsystem
// still own their own reconstructed fields and compiler contexts.
struct TitleFrameView
{
    unsigned char unknown000[0x10];
    ChainElem *draw;
    unsigned char unknown014[8];
    int mode;
    unsigned char unknown020[8];
    MenuCursor menu;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    unsigned char unknown2C8[0x5900];
    int pendingMusicFrames;
    unsigned int startupFlags;

    int Update();
};

typedef char TitleFrameTimer[(offsetof(TitleFrameView, timer) == 0x2B4) ? 1 : -1];
typedef char TitleFrameMusic[(offsetof(TitleFrameView, pendingMusicFrames) == 0x5BC8) ? 1 : -1];

int __stdcall UpdateTitleMusicRoom(void *title);
// Names remain provisional until the individual page owners are recovered.
void UpdateTitleMode1(TitleFrameView *title);           // 0x00445E50
void UpdateTitleMode3(TitleFrameView *title);           // 0x00446950
void UpdateTitleMode4(TitleFrameView *title);           // 0x00448A20
int UpdateTitleMode5(TitleFrameView *title);            // 0x00449CE0
void UpdateTitleMode8(TitleFrameView *title);           // 0x00449FE0
void __stdcall UpdateTitleMode10(TitleFrameView *title); // 0x0044C3F0
void __stdcall UpdateTitleMode11(TitleFrameView *title); // 0x0044B680
void UpdateTitleMode14(TitleFrameView *title);          // 0x0044D560
void UpdateTitleMode15(TitleFrameView *title);          // 0x0044DF00
int UpdateTitleMode16(TitleFrameView *title);           // 0x0044E890
RibReplayMgr *__stdcall LoadTitleDemo(const char *path); // 0x004410F0
void DestroyTitleDemo(RibReplayMgr *replay);             // 0x00440E80

extern unsigned short g_TitleHeldInput;
extern int g_TitleIdleFrames;
extern int g_TitleDemoIndex;
extern const char *g_TitleDemoPaths[3];
extern char g_TitleReplayPath[];
extern int g_TitlePreviousRank;
extern int g_TitleStartupRoute;

namespace {
__forceinline void ClampInitialCursor(MenuCursor &cursor, int index)
{
    if (!cursor.count)
        cursor.value = index;
    else if (index >= cursor.count)
        cursor.value = cursor.count - 1;
    else
        cursor.value = index;
}

__forceinline void TickTitleTimer(ZunTimer &timer)
{
    timer.previous = timer.current;
    if (*timer.gameSpeed > (double)0.99f && *timer.gameSpeed < 1.01f)
    {
        ++timer.current;
        timer.currentF = (float)((double)timer.currentF + 1.0);
    }
    else
    {
        const float next = *timer.gameSpeed + timer.currentF;
        timer.currentF = next;
        timer.current = (int)next;
    }
}
}

__declspec(noinline) int TitleFrameView::Update()
{
    Ow1ModeOwner *modeOwner = reinterpret_cast<Ow1ModeOwner *>(this);
    if (mode == 1)
    {
        ++g_TitleIdleFrames;
        if (g_TitleHeldInput != 0)
        {
            g_TitleIdleFrames = 0;
        }
        else if (g_TitleIdleFrames >= 1800)
        {
            g_RibGameState.flags = (g_RibGameState.flags & ~0x40U) | 0x20U;
            strcpy(g_TitleReplayPath, g_TitleDemoPaths[g_TitleDemoIndex]);
            RibReplayMgr *replay = LoadTitleDemo(g_TitleReplayPath);
            g_TitleDemoIndex = (g_TitleDemoIndex + 1) % 3;
            int first = 0;
            for (; first < 17; ++first)
                if (replay->slots[first].stageHeader != NULL)
                    break;
            g_RibGameState.stageNum = first;
            g_Sp4B4D18 = first;
            g_GtCurStageInfo = &g_GtStageTable[first];
            g_Sp4D33C0 = 13;
            g_RibGameState.field38 = replay->dataHeader->field60;
            g_TitlePreviousRank = g_RibGameState.rank;
            g_RibGameState.rank = replay->dataHeader->rank;
            DestroyTitleDemo(replay);
            operator delete(replay);
            g_TitleStartupRoute = 1;
            g_TitleIdleFrames = 0;
        }
    }
    if ((startupFlags & 1) && ++pendingMusicFrames >= 5)
    {
        char track[256];
        const char *path = "bgm/th128_07.wav";
        int i = 0;
        char c;
        do
        {
            c = path[i];
            track[i++] = c;
        } while (c != '\0');
        char *ext = strrchr(track, '.');
        ext[1] = 'w';
        ext[2] = 'a';
        ext[3] = 'v';
        g_SoundManager.EnqueueBgmCommand(1, 0, track);
        if (g_Ow8SoundFlags & 0x10)
            g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
        g_SoundManager.EnqueueBgmCommand(2, 0, "dummy");
        g_Ow8ScoreFile->bgmHeard[0] = 1;
        startupFlags &= ~1U;
        pendingMusicFrames = 0;
    }
    switch (mode)
    {
    case 0:
    {
        AnmManager *anm = g_AnmManager;
        anm->MarkResourceVmsForDelete(anm->loadedAnms[5]);
        anm->MarkResourceVmsForDelete(anm->loadedAnms[6]);
        anm->MarkResourceVmsForDelete(anm->loadedAnms[2]);
        anm->MarkResourceVmsForDelete(anm->loadedAnms[0]);
        Ow13StopAsciiPauseVm();
        const int route = g_TitleStartupRoute;
        if (route == 3)
        {
            menu.count = 10;
            ClampInitialCursor(menu, 0);
            menu.Push();
            Ow1SetMode(modeOwner, 14);
            draw->flags |= 2U;
            g_TitleStartupRoute = 1;
            goto mode14;
        }
        if (!(g_RibGameState.flags & 0x20U))
        {
            startupFlags |= 1U;
            pendingMusicFrames = 0;
        }
        else
        {
            startupFlags &= ~1U;
            g_RibGameState.rank = g_TitlePreviousRank;
        }
        g_RibGameState.flags &= ~0x20U;
        if (route == 0)
        {
            startupFlags |= 2U;
            Ow1SetMode(modeOwner, 1);
            g_TitleStartupRoute = 1;
        }
        else
        {
            startupFlags &= ~2U;
            if (route == 1)
            {
                Ow1SetMode(modeOwner, 1);
                draw->flags |= 2U;
                UpdateTitleMode1(this);
                break;
            }
            if (route == 2)
            {
                menu.count = 10;
                ClampInitialCursor(menu, 3);
                menu.Push();
                Ow1SetMode(modeOwner, 11);
                draw->flags |= 2U;
                g_TitleStartupRoute = 1;
                goto mode11;
            }
        }
    }
    case 1:
        draw->flags |= 2U;
        UpdateTitleMode1(this);
        break;
    case 3: UpdateTitleMode3(this); break;
    case 4: UpdateTitleMode4(this); break;
    case 2:
        g_Sp4D33C0 = (~(g_Sp4D33F8 >> 13) & 1U) | 2U;
    case 9:
    case 12:
        Ow8BgmRestart();
        break;
    case 5: UpdateTitleMode5(this); break;
    case 8: UpdateTitleMode8(this); break;
    case 13: UpdateTitleMusicRoom(this); break;
    case 16: UpdateTitleMode16(this); break;
    case 10: UpdateTitleMode10(this); break;
    case 15: UpdateTitleMode15(this); break;
    case 11:
mode11:
        UpdateTitleMode11(this);
        break;
    case 14:
mode14:
        UpdateTitleMode14(this);
        break;
    }
    TickTitleTimer(timer);
    return 1;
}
}

int __fastcall CbeCb445c80(void *title)
{
    return static_cast<th128::TitleFrameView *>(title)->Update();
}
