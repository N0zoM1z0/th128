#include "AnmHelpers.hpp"
#include "AnmManager.hpp"
#include "AnmText.hpp"
#include "AsciiStartup.hpp"
#include "CardIceHelpers.hpp"
#include "CleanSmallWaveB.hpp"
#include "FileSystem.hpp"
#include "InputBatch1.hpp"
#include "MenuCursor.hpp"
#include "OpusWave01.hpp"
#include "OpusWave08.hpp"
#include "TitleArchiveHelpers.hpp"
#include "ZeroCallMedium11.hpp"

#include <math.h>
#include <stdlib.h>

namespace th128 {
namespace {
// Music Room view of the TitleInf owner, used at 0x0044E9A0.
struct MusicRoomTitle
{
    unsigned char unknown000[0x14];
    AnmResource *menuAnm;
    unsigned char unknown018[0x0C];
    int step;
    MenuCursor cursor;
    unsigned char unknown100[0x1B4];
    ZunTimer timer;
    unsigned char unknown2C8[0x1B8];
    AnmId background;
    unsigned char unknown484[0x19C];
    AnmId header;
    unsigned char unknown624[0x40];
    AnmId trackLabels[20];
    AnmId commentLabels[8];
    unsigned char unknown6D4[4];
    int trackCount;
    int nextComment;
    int currentTrack;
    int confirmUnheard;
    char filenames[32][64];
    char names[32][66];
    char comments[32 * 8][66];
    int firstVisible;
    unsigned char unknown592C[0x298];
    char *musicText;
};

typedef char MusicRoomBackground[(offsetof(MusicRoomTitle, background) == 0x480) ? 1 : -1];
typedef char MusicRoomTrackLabels[(offsetof(MusicRoomTitle, trackLabels) == 0x664) ? 1 : -1];
typedef char MusicRoomFilenames[(offsetof(MusicRoomTitle, filenames) == 0x6E8) ? 1 : -1];
typedef char MusicRoomNames[(offsetof(MusicRoomTitle, names) == 0xEE8) ? 1 : -1];
typedef char MusicRoomComments[(offsetof(MusicRoomTitle, comments) == 0x1728) ? 1 : -1];
typedef char MusicRoomScroll[(offsetof(MusicRoomTitle, firstVisible) == 0x5928) ? 1 : -1];
typedef char MusicRoomText[(offsetof(MusicRoomTitle, musicText) == 0x5BC4) ? 1 : -1];

// Shared layouts still have independent oracle views in the title and card code.
__forceinline AnmTextVmView *Text(AnmVm *vm)
{
    return reinterpret_cast<AnmTextVmView *>(vm);
}

__forceinline void SetTrackLabelInterrupt(AnmVm *vm, short interrupt)
{
    if (vm->stopCallback != NULL)
        vm->stopCallback(vm, interrupt);
    vm->currentFrame = interrupt;
}

__forceinline void SlideTrackLabel(AnmVm *vm, const ZunVec3 &position)
{
    Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(vm),
        reinterpret_cast<const Zc11Float3 *>(&vm->secondaryPosition),
        reinterpret_cast<const Zc11Float3 *>(&position), 4, 0);
}

__forceinline void SelectTrack(MenuCursor &cursor, int index)
{
    const int limit = cursor.count;
    if (limit != 0)
    {
        if (index >= limit)
            cursor.value = limit - 1;
        else if (index < 0)
            cursor.value = 0;
        else
            cursor.value = index;
    }
    else
        cursor.value = index;
}

__forceinline void ResetMusicRoomTimer(ZunTimer &timer)
{
    if (!timer.initialized)
    {
        timer.current = 0;
        timer.previous = -999999;
        timer.currentF = 0.0f;
        timer.gameSpeed = &g_TimeScale;
        timer.initialized = 1;
    }
    timer.current = 0;
    timer.currentF = 0.0f;
    timer.previous = -1;
}
}

extern AnmResource *g_MusicRoomCommentAnm;
extern const char *g_MusicRoomUnheardLines[8];

static __forceinline void RevealMusicComment(MusicRoomTitle *title)
{
    if (title->timer.current % 2 == 0 && title->nextComment < 8)
    {
        AnmVm *vm = AnmHelpers::ResolveVmIdPtr(&title->commentLabels[title->nextComment]);
        const int track = title->currentTrack;
        if (!g_Ow8ScoreFile->bgmHeard[track] && title->confirmUnheard)
            Text(vm)->DrawTextAt(0x8080FF, 0, 0, 0, 0, g_MusicRoomUnheardLines[title->nextComment]);
        else
            Text(vm)->DrawTextAt(0xFFFFFF, 0, 0, 0, 0, title->comments[track * 8 + title->nextComment]);
        reinterpret_cast<CardAnmVmMini *>(vm)->SetInterrupt(2);
        ++title->nextComment;
    }
}

int __stdcall UpdateTitleMusicRoom(void *owner)
{
    MusicRoomTitle *title = static_cast<MusicRoomTitle *>(owner);
    MenuCursor *cursor;
    ZunVec3 position;
    switch (title->step)
    {
    case 0:
        if (title->timer.current == 1)
        {
            cursor = &title->cursor;
            title->cursor.count = 6;
            SelectTrack(*cursor, 0);
            if (title->header.id == 0)
            {
                const AnmId header = g_AsciiStartup->resource->CreateVmByScript(24, NULL, 23, 0);
                title->header = header;
            }
            {
                const AnmId background = title->menuAnm->CreateVmByScript(110, NULL, 23, 0);
                title->background = background;
            }

            int count = 0;
            int remaining;
            title->musicText = reinterpret_cast<char *>(FileSystem::OpenPath("musiccmt.txt", &remaining, 0));
            char *line = title->musicText;
            if (line == NULL)
                goto close;
            if (remaining > 0)
            {
                char (*filename)[64] = title->filenames;
                char (*name)[66] = title->names;
                char (*comment)[66] = title->comments;
                do
                {
                    if (*line == '#' || *line != '@')
                        line = const_cast<char *>(TaSkipLine(line, &remaining));
                    else
                    {
                        line = CsbReadTextLine(line + 1, *filename, &remaining);
                        line = CsbReadTextLine(line, *name, &remaining);
                        for (int i = 0; i < 8; ++i, ++comment)
                            line = CsbReadTextLine(line, *comment, &remaining);
                        ++count;
                        ++filename;
                        ++name;
                    }
                } while (remaining > 0);
            }
            title->cursor.count = count;
            SelectTrack(*cursor, 0);
            title->firstVisible = 0;
            title->trackCount = count;
            for (int i = 0; i < 8; ++i)
                title->commentLabels[i] = g_MusicRoomCommentAnm->CreateVmByScript(41 + i, NULL, 23, 0);
            title->nextComment = 0;
            title->currentTrack = 0;
            title->confirmUnheard = 0;
        }
        if (title->timer.current < 10)
        {
            const int tick = title->timer.current;
            position.x = 64.0f;
            position.y = (float)(96.0 - title->firstVisible * 20.0 + (tick * 40 - 40));
            position.z = 0.0f;
            int i = 2 * tick - 2;
            AnmId *label = &title->trackLabels[i];
            char (*name)[66] = &title->names[i];
            for (; i < title->timer.current * 2; ++i, ++label, ++name)
            {
                if (i >= title->trackCount)
                    break;
                const AnmId created = title->menuAnm->CreateVmByScript(154 + i, NULL, 23, 0);
                *label = created;
                AnmVm *vm = g_AnmManager->GetVmById(created);
                if (vm == NULL)
                    label->id = 0;
                if (g_Ow8ScoreFile->bgmHeard[i])
                    Text(vm)->DrawTextAt(0xFFFFFF, 0, 0, 0, 0, *name);
                else
                    Text(vm)->DrawTextAt(0xFFFFFF, 0, 0, 0, 0,
                        "No.%2d " "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48", i + 1);
                if (i >= title->firstVisible && i < title->firstVisible + 10)
                    vm->flags |= 2U;
                else
                    vm->flags &= ~2U;
                if (i == title->cursor.value)
                    position.x = (float)(position.x - 4.0);
                SlideTrackLabel(vm, position);
                if (i == title->cursor.value)
                    position.x = (float)(position.x + 4.0);
                position.y = (float)(position.y + 20.0);
                SetTrackLabelInterrupt(vm, (short)(2 + (i != title->cursor.value)));
            }
        }
        if (title->timer.current < 10)
            return 0;
        title->step = 1;
        ResetMusicRoomTimer(title->timer);
        return 0;
    case 1:
        RevealMusicComment(title);
        if (title->timer.current > 4)
            reinterpret_cast<TaTitleMgrExact *>(title)->SetSubStateAndResetTimer(2);
        return 0;
    case 2:
        RevealMusicComment(title);
        cursor = &title->cursor;
        cursor->previous = cursor->value;
        if ((g_Ib1InputStates[0].pressed & 0x10) || (g_Ib1InputStates[0].repeated & 0x10))
            cursor->Move(-1);
        if ((g_Ib1InputStates[0].pressed & 0x20) || (g_Ib1InputStates[0].repeated & 0x20))
            cursor->Move(1);
        if (cursor->previous != cursor->value)
        {
            g_SoundManager.PlaySfx(10);
            const int firstVisible = title->firstVisible;
            const int selection = cursor->value;
            if (selection < firstVisible)
                title->firstVisible = selection;
            else if (selection >= firstVisible + 10)
                title->firstVisible = selection - 9;
            position.x = 64.0f;
            position.y = (float)(96.0 - title->firstVisible * 20.0);
            position.z = 0.0f;
            int i = 0;
            if (i < title->trackCount)
            {
                AnmId *label = title->trackLabels;
                do
                {
                    AnmVm *vm = g_AnmManager->GetVmById(*label);
                    if (vm == NULL)
                        label->id = 0;
                    if (i >= title->firstVisible && i < title->firstVisible + 10)
                        vm->flags |= 2U;
                    else
                        vm->flags &= ~2U;
                    if (i == cursor->value)
                        position.x = (float)(position.x - 4.0);
                    float distance = vm->secondaryPosition.y - position.y;
                    distance = (float)fabs(static_cast<double>(distance));
                    if (distance < 40.0f)
                        SlideTrackLabel(vm, position);
                    else
                        vm->secondaryPosition = position;
                    if (i == cursor->value)
                        position.x = (float)(position.x + 4.0);
                    position.y = (float)(position.y + 20.0);
                    SetTrackLabelInterrupt(vm, i == cursor->value ? 2 : 3);
                    ++i;
                    ++label;
                } while (i < title->trackCount);
            }
            if (title->nextComment >= 8)
                title->confirmUnheard = 0;
        }
        if (g_Ib1InputStates[0].pressed & 0x80201)
        {
            for (int i = 0; i < 8; ++i)
                g_AnmManager->StopVmById(title->commentLabels[i], 3);
            title->currentTrack = cursor->value;
            title->nextComment = 0;
            ResetMusicRoomTimer(title->timer);
            if (!g_Ow8ScoreFile->bgmHeard[title->currentTrack] && !title->confirmUnheard)
            {
                if (g_Ow8SoundFlags & 0x10)
                    g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
                else
                    g_SoundManager.EnqueueBgmCommand(3, 0, "dummy");
                title->confirmUnheard = 1;
                return 0;
            }
            Ow8PlayBgmFile(0, title->filenames[cursor->value]);
            if (g_Ow8SoundFlags & 0x10)
                g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
            g_SoundManager.EnqueueBgmCommand(2, 0, "dummy");
            // The target sets the first heard byte, not the selected slot.
            g_Ow8ScoreFile->bgmHeard[0] = 1;
            title->confirmUnheard = 0;
            return 0;
        }
        if ((g_Ib1InputStates[0].pressed & 0x102) == 0)
            return 0;
close:
        if (title->musicText != NULL)
        {
            free(title->musicText);
            title->musicText = NULL;
        }
        title->musicText = NULL;
        cursor->Pop();
        for (int i = 0; i < title->trackCount; ++i)
            g_AnmManager->StopVmById(title->trackLabels[i], 1);
        for (int i = 0; i < 8; ++i)
            g_AnmManager->StopVmById(title->commentLabels[i], 1);
        g_SoundManager.PlaySfx(9);
        title->step = 3;
        ResetMusicRoomTimer(title->timer);
        return 0;
    case 3:
        if (title->timer.current >= 10)
        {
            g_AnmManager->StopVmById(title->background, 1);
            title->background.id = 0;
            Ow1SetMode(reinterpret_cast<Ow1ModeOwner *>(title), 1);
            Ow8PlayBgmFile(0, "bgm/th128_07.wav");
            Ow8BgmPlayHeard(0, 0);
            title->cursor.Pop();
        }
        return 0;
    }
    return 0;
}
} // namespace th128
