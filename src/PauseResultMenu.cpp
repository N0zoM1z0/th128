#include "PauseResultMenu.hpp"

#include "AnmHelpers.hpp"
#include "EffectBitmapHelpers.hpp"
#include "HelpInf.hpp"
#include "MenuAnmResource.hpp"
#include "OpusWave02.hpp"
#include "OpusWave03.hpp"
#include "OpusWave08.hpp"
#include "OpusWave09.hpp"
#include "OpusWave21.hpp"
#include "ReplayInitBatch.hpp"
#include "ScoreNameEntry.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "UpdateTimer.hpp"
#include <new>
#include <stdio.h>
#include <string.h>

namespace th128 {
extern unsigned int g_PauseInputPressed;
extern unsigned int g_PauseInputRepeat;
extern const char g_PauseNameChars[];
extern EffMode558 g_FrameEffectMode;
extern int g_ScoreNameGameMode;
extern int g_ScoreNameGameModeShown;
extern const char **g_ScoreNameStageNames;
extern const char *g_ScoreNameNormalStages[];

static_assert(offsetof(PauseResultMenu, menuResource) == 0x2DC, "result menu ANM resource");

namespace {
const unsigned int kConfirm = 0x80201;
const unsigned int kCancel = 0x102;

__forceinline bool Direction(unsigned char mask)
{
    return (reinterpret_cast<const unsigned char &>(g_PauseInputPressed) & mask) ||
           (reinterpret_cast<const unsigned char &>(g_PauseInputRepeat) & mask);
}

__forceinline void Select(MenuCursor &cursor, int selection)
{
    if (cursor.count == 0)
        cursor.value = selection;
    else if (selection >= cursor.count)
        cursor.value = cursor.count - 1;
    else
        cursor.value = selection;
}

__forceinline void SelectResultCursor(MenuCursor &cursor, int selection)
{
    if (cursor.count != 0)
        cursor.value = (selection >= cursor.count) ? cursor.count - 1 : (selection < 0 ? 0 : selection);
    else
        cursor.value = selection;
}

__forceinline void ReadNameDirections(MenuCursor &cursor)
{
    cursor.previous = cursor.value;
    if (Direction(0x10)) cursor.Move(-13);
    if (Direction(0x20)) cursor.Move(13);
    if (Direction(0x40)) {
        const int selected = cursor.value;
        if (selected % 13 != 0)
            cursor.Move(-1);
        else
            cursor.Move(12);
    }
    if (Direction(0x80)) {
        const int selected = cursor.value;
        if (selected % 13 != 12)
            cursor.Move(1);
        else
            cursor.Move(-12);
    }
    if (cursor.previous != cursor.value)
        g_SoundManager.PlaySfx(10);
}

__forceinline void SetNameChar(ReplayPlayerName &name, int index, char c)
{
    name.text[index] = c;
}

__forceinline void DisableItem(MenuCursor &cursor, int item)
{
    cursor.disabled[cursor.disabledCount] = item;
    cursor.disabledCount++;
}

__forceinline void ResultMenuInterrupt(AnmId id, int value)
{
    g_AnmManager->StopVmById(id, static_cast<short>(value));
}
}

// After a failed run, handle score naming, retry, replay saving and help.
void PauseResultMenu::TickGameOver()
{
    char filename[64];
    ScoreNameEntry &score = reinterpret_cast<ScoreNameEntry &>(*this);
    switch (state) {
    case 0xD:
        if (stateTimer.current >= 10 && (g_PauseInputPressed & kConfirm)) {
            g_SoundManager.PlaySfx(7);
            state = 0xE;
            g_AnmManager->StopVmById(menuVm, 2);
            SetUpdateTimerCurrent(&stateTimer, 0);
        }
        break;

    case 0xE: {
        if (stateTimer.current < 10)
            break;
        SpGuiMgr::SyncScore();
        score.BeginEntry();
        SetUpdateTimerCurrent(&stateTimer, 0);
        if (!score.rejected) {
            state = 0x13;
            AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
            break;
        }
        menuVm = menuResource->CreateMenuVm(0x6D);
        state = 0xF;
        cursor.count = 5;
        cursor.wraps = 1;
        if (g_RibGameState.field68 > 0)
            DisableItem(cursor, 2);
        if (g_RibGameState.field68 >= 5) {
            DisableItem(cursor, 0);
            SelectResultCursor(cursor, 1);
        } else {
            SelectResultCursor(cursor, 0);
        }
        g_AnmManager->StopVmById(menuVm, 3);
        g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
        break;
    }

    case 0xF: {
        MenuCursor &choice = cursor;
        choice.previous = choice.value;
        if (Direction(0x10)) choice.Move(-1);
        if (Direction(0x20)) choice.Move(1);
        if (choice.previous != choice.value) {
            g_AnmManager->StopVmById(menuVm, (short)(choice.value + 7));
            g_SoundManager.PlaySfx(10);
        }
        if (g_PauseInputPressed & kConfirm) {
            const int selected = choice.value;
            AnmId child;
            const unsigned int *id = AnmHelpers::FindChildIdByIdPtr(&child.id, &menuVm, selected + 0x68);
            g_AnmManager->StopVmById(*reinterpret_cast<const AnmId *>(id), 6);
            g_SoundManager.PlaySfx(7);
            state = 0x15;
            SetUpdateTimerCurrent(&stateTimer, 0);
            SpGuiMgr::SyncScore();
            switch (cursor.value) {
            case 2: {
                state = 0x11;
                SetUpdateTimerCurrent(&stateTimer, 0);
                AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
                cursor.Push();
                cursor.count = 25;
                cursor.wraps = 1;
                SelectResultCursor(cursor, 0);
                int i = 1;
                ReplayManagerView **slot = replaySlots;
                for (; i <= 25; ++i, ++slot) {
                    sprintf(filename, "th128_%.2d.rpy", i);
                    *slot = LoadReplaySlot(filename);
                }
                break;
            }
            case 1:
            case 4:
                state = 0x15;
                SetUpdateTimerCurrent(&stateTimer, 0);
                g_SoundManager.PlaySfx(7);
                break;
            case 3:
                state = 0x14;
                break;
            }
        }
        if (g_PauseInputPressed & kCancel) {
            g_SoundManager.PlaySfx(9);
            if (cursor.value != 1) {
                SelectResultCursor(cursor, 1);
                g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
            }
        }
        break;
    }

    case 0x10:
        break;

    case 0x11:
        if (stateTimer.current < 10)
            break;
        {
            MenuCursor &choice = cursor;
            choice.previous = choice.value;
            if (Direction(0x10)) choice.Move(-1);
            if (Direction(0x20)) choice.Move(1);
            if (choice.previous != choice.value)
                g_SoundManager.PlaySfx(10);
        }
        if (g_PauseInputPressed & kConfirm) {
            state = 0x12;
            SetUpdateTimerCurrent(&stateTimer, 0);
            SelectResultCursor(nameCursor, 0);
            nameCursor.count = 0x5B;
            nameCursor.wraps = 1;
            if (replayClearEligible != 0 && (g_RibGameState.flags & 0x10U) == 0)
                Ow2StampReplayStage(1);
            else
                Ow2StampReplayStage(0);
            strcpy(replayName.text, g_Ow3ScoreFile->defaultName);
            nameLength = 0;
            if (strcmp(replayName.text, "        ") != 0)
                nameCursor.Move(-1);
            int length = 8;
            while (length > 0 && replayName.text[length - 1] == ' ')
                --length;
            nameLength = length;
            g_SoundManager.PlaySfx(7);
            break;
        }
        if (g_PauseInputPressed & kCancel) {
            state = 0xF;
            SetUpdateTimerCurrent(&stateTimer, 0);
            AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
            cursor.Pop();
            cursor.count = 5;
            cursor.wraps = 1;
            g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
            for (int i = 0; i < 25; ++i) {
                ReplayManagerView *&slot = replaySlots[i];
                delete slot;
                slot = 0;
            }
            state = 0xF;
            SetUpdateTimerCurrent(&stateTimer, 0);
            g_SoundManager.PlaySfx(9);
        }
        break;

    case 0x12:
        if (stateTimer.current < 10)
            break;
        ReadNameDirections(nameCursor);
        if (g_PauseInputPressed & kConfirm) {
            const int key = nameCursor.value;
            if (key < 0x58) {
                if (nameLength < 8) {
                    SetNameChar(replayName, nameLength, g_PauseNameChars[key]);
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                } else {
                        SetNameChar(replayName, nameLength - 1, g_PauseNameChars[key]);
                }
                    g_SoundManager.PlaySfx(7);
            } else if (key == 0x58) {
                if (nameLength < 8) {
                    SetNameChar(replayName, nameLength, ' ');
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                } else {
                        SetNameChar(replayName, nameLength - 1, ' ');
                }
                    g_SoundManager.PlaySfx(7);
            } else if (key == 0x59) {
                if (nameLength != 0) {
                    --nameLength;
                SetNameChar(replayName, nameLength, ' ');
                    g_SoundManager.PlaySfx(9);
                }
                break;
            } else if (key == 0x5A) {
                g_SoundManager.PlaySfx(18);
                sprintf(filename, "th128_%.2d.rpy", cursor.value + 1);
                ReleaseReplayManager(replaySlots[cursor.value]);
                replayName.SaveReplay(filename, 0);
                const int slot = cursor.value;
                replaySlots[slot] = LoadReplaySlot(filename);
                state = 0x11;
                SetUpdateTimerCurrent(&stateTimer, 0);
                strcpy(g_Ow3ScoreFile->defaultName, replayName.text);
                break;
            } else {
                g_SoundManager.PlaySfx(7);
            }
        }
        if (g_PauseInputPressed & kCancel) {
            g_SoundManager.PlaySfx(9);
            if (nameLength == 0) {
                state = 0x11;
                SetUpdateTimerCurrent(&stateTimer, 0);
            } else {
                --nameLength;
                SetNameChar(replayName, nameLength, ' ');
            }
        }
        break;

    case 0x13:
        if (stateTimer.current < 10)
            break;
        if (!score.rejected)
            ReadNameDirections(nameCursor);
        if (g_PauseInputPressed & kConfirm) {
            if (!score.rejected) {
                const int key = nameCursor.value;
                if (key < 0x58) {
                    if (nameLength < 8) {
                        SetNameChar(replayName, nameLength, g_PauseNameChars[key]);
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                    } else {
                        SetNameChar(replayName, nameLength - 1, g_PauseNameChars[key]);
                    }
                } else if (key == 0x58) {
                    if (nameLength < 8) {
                        SetNameChar(replayName, nameLength, ' ');
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                    } else {
                        SetNameChar(replayName, nameLength - 1, ' ');
                    }
                } else if (key == 0x59) {
                    if (nameLength == 0)
                        break;
                    --nameLength;
                    SetNameChar(replayName, nameLength, ' ');
                } else if (key == 0x5A) {
                    char *entry = reinterpret_cast<char *>(g_Ow3ScoreFile->rankTables[g_RibGameState.route]);
                    entry += 0x16 + (g_RibGameState.rank * 10 + cursor.value) * 0x20;
                    strcpy(entry, replayName.text);
                    strcpy(g_Ow3ScoreFile->defaultName, replayName.text);
                    goto OpenResultMenu;
                }
                g_SoundManager.PlaySfx(7);
                break;
            }
        } else {
            if ((g_PauseInputPressed & kCancel) == 0)
                break;
            if (cursor.value >= 0) {
                if (nameLength != 0) {
                    g_SoundManager.PlaySfx(9);
                    --nameLength;
                    SetNameChar(replayName, nameLength, ' ');
                }
                break;
            }
        }
    OpenResultMenu:
        menuVm = menuResource->CreateMenuVm(0x6D);
        AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
        state = 0xF;
        cursor.count = 5;
        cursor.wraps = 1;
        SelectResultCursor(cursor, 0);
        g_AnmManager->StopVmById(menuVm, 3);
        g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
        break;

    case 0x15:
        if (stateTimer.current < 12)
            break;
        reinterpret_cast<Ow21PauseMenu *>(this)->LeaveTo15();
        state = 0x1D;
        switch (cursor.value) {
        case 0:
            if (replayClearEligible == 0) {
                if (g_RibGameState.stageNum == 16) {
                    g_Sp4D33C0 = 14;
                    break;
                }
                const int continues = g_RibGameState.field68 + 1;
                g_RibGameState.fieldA4 = 20000;
                g_RibGameState.fieldA8 = 0;
                g_RibGameState.field68 = continues;
                if (continues >= 10)
                    g_RibGameState.field68 = 9;
                g_RibGameState.score = 0;
                g_Ow9Gameplay->flags &= ~0x10U;
                SpResumeAllSoundBuffers();
                Ow8BgmUnpause();
                g_Ow9TimeScale = savedTimeScale;
                if (g_Ow9Gui->panel != 0)
                    Oc1ShowGuiAnms(g_Ow9Gui->panel);
                g_Ow9InputMode = savedInputMode;
                state = 0;
                break;
            }
            // A cleared run cannot be continued.
            goto LeaveGameOver;
        case 1:
        case 2:
            g_FrameEffectMode.SetMode558(4);
            break;
        case 4:
        LeaveGameOver:
            g_Sp4D33C0 = 10;
            break;
        }
        break;

    case 0x14:
        if (stateTimer.current == 20) {
            AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
            HelpInf::Create();
        }
        if (g_HelpInf != 0 && g_HelpInf->exitRequested != 0) {
            HelpInf::Destroy();
            state = 0xF;
            SetUpdateTimerCurrent(&stateTimer, 0);
            AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
        }
        break;
    }
}

// The cleared-run result states share the score and replay views with game over.
void PauseResultMenu::TickStageClear()
{
    char filename[64];
    ScoreNameEntry &score = reinterpret_cast<ScoreNameEntry &>(*this);
    switch (state) {
    case 0x16:
        if (stateTimer.current >= 10 && (g_PauseInputPressed & kConfirm)) {
            g_SoundManager.PlaySfx(7);
            state = 0x17;
            g_AnmManager->StopVmById(menuVm, 2);
            SetUpdateTimerCurrent(&stateTimer, 0);
        }
        break;

    case 0x17:
        if (stateTimer.current < 10)
            break;
        SpGuiMgr::SyncScore();
        score.BeginEntry();
        SetUpdateTimerCurrent(&stateTimer, 0);
        if (!score.rejected) {
            state = 0x1B;
            AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
            break;
        }
        menuVm = menuResource->CreateMenuVm(0x6D);
        // A rejected score enters the common result state, not 0x18.
        state = 0xF;
        cursor.count = 3;
        cursor.wraps = 1;
        SelectResultCursor(cursor, 0);
        g_AnmManager->StopVmById(menuVm, 3);
        g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
        break;

    case 0x18: {
        MenuCursor &choice = cursor;
        choice.previous = choice.value;
        if (Direction(0x10)) choice.Move(-1);
        if (Direction(0x20)) choice.Move(1);
        if (choice.previous != choice.value) {
            g_AnmManager->StopVmById(menuVm, (short)(choice.value + 7));
            g_SoundManager.PlaySfx(10);
        }
        if (g_PauseInputPressed & kConfirm) {
            const int selected = choice.value;
            AnmId child;
            const unsigned int *id = AnmHelpers::FindChildIdByIdPtr(&child.id, &menuVm, selected + 0x68);
            g_AnmManager->StopVmById(*reinterpret_cast<const AnmId *>(id), 6);
            g_SoundManager.PlaySfx(7);
            state = 0x1C;
            SetUpdateTimerCurrent(&stateTimer, 0);
            SpGuiMgr::SyncScore();
            switch (cursor.value) {
            case 0:
            case 2:
                state = 0x1C;
                SetUpdateTimerCurrent(&stateTimer, 0);
                g_SoundManager.PlaySfx(7);
                break;
            case 1: {
                state = 0x19;
                SetUpdateTimerCurrent(&stateTimer, 0);
                AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
                cursor.Push();
                cursor.count = 25;
                cursor.wraps = 1;
                SelectResultCursor(cursor, 0);
                int i = 1;
                ReplayManagerView **slot = replaySlots;
                for (; i <= 25; ++i, ++slot) {
                    sprintf(filename, "th128_%.2d.rpy", i);
                    *slot = LoadReplaySlot(filename);
                }
                break;
            }
            }
        }
        if (g_PauseInputPressed & kCancel) {
            g_SoundManager.PlaySfx(9);
            if (cursor.value != 0) {
                SelectResultCursor(cursor, 0);
                goto RefreshStageClearSelection;
            }
        }
        break;
    }

    case 0x19:
        if (stateTimer.current < 10)
            break;
        {
            MenuCursor &choice = cursor;
            choice.previous = choice.value;
            if (Direction(0x10)) choice.Move(-1);
            if (Direction(0x20)) choice.Move(1);
            if (choice.previous != choice.value)
                g_SoundManager.PlaySfx(10);
        }
        if (g_PauseInputPressed & kConfirm) {
            state = 0x1A;
            SetUpdateTimerCurrent(&stateTimer, 0);
            SelectResultCursor(nameCursor, 0);
            nameCursor.count = 0x5B;
            nameCursor.wraps = 1;
            if (replayClearEligible != 0 && (g_RibGameState.flags & 0x10U) == 0)
                Ow2StampReplayStage(1);
            else
                Ow2StampReplayStage(0);
            strcpy(replayName.text, g_Ow3ScoreFile->defaultName);
            nameLength = 0;
            if (strcmp(replayName.text, "        ") != 0)
                nameCursor.Move(-1);
            int length = 8;
            while (length > 0 && replayName.text[length - 1] == ' ')
                --length;
            nameLength = length;
            g_SoundManager.PlaySfx(7);
            break;
        }
        if (g_PauseInputPressed & kCancel) {
            state = 0x18;
            SetUpdateTimerCurrent(&stateTimer, 0);
            AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
            cursor.Pop();
            cursor.count = 3;
            cursor.wraps = 1;
            g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
            for (int i = 0; i < 25; ++i) {
                ReplayManagerView *&slot = replaySlots[i];
                delete slot;
                slot = 0;
            }
            state = 0x18;
            SetUpdateTimerCurrent(&stateTimer, 0);
            g_SoundManager.PlaySfx(9);
        }
        break;

    case 0x1A:
        if (stateTimer.current < 10)
            break;
        ReadNameDirections(nameCursor);
        if (g_PauseInputPressed & kConfirm) {
            const int key = nameCursor.value;
            if (key < 0x58) {
                if (nameLength < 8) {
                    SetNameChar(replayName, nameLength, g_PauseNameChars[key]);
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                } else {
                        SetNameChar(replayName, nameLength - 1, g_PauseNameChars[key]);
                }
                    g_SoundManager.PlaySfx(7);
            } else if (key == 0x58) {
                if (nameLength < 8) {
                    SetNameChar(replayName, nameLength, ' ');
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                } else {
                        SetNameChar(replayName, nameLength - 1, ' ');
                }
                    g_SoundManager.PlaySfx(7);
            } else if (key == 0x59) {
                if (nameLength != 0) {
                    --nameLength;
                SetNameChar(replayName, nameLength, ' ');
                    g_SoundManager.PlaySfx(9);
                }
                break;
            } else if (key == 0x5A) {
                g_SoundManager.PlaySfx(18);
                sprintf(filename, "th128_%.2d.rpy", cursor.value + 1);
                ReleaseReplayManager(replaySlots[cursor.value]);
                replayName.SaveReplay(filename, 0);
                const int slot = cursor.value;
                replaySlots[slot] = LoadReplaySlot(filename);
                state = 0x19;
                SetUpdateTimerCurrent(&stateTimer, 0);
                strcpy(g_Ow3ScoreFile->defaultName, replayName.text);
                break;
            } else {
                g_SoundManager.PlaySfx(7);
            }
        }
        if (g_PauseInputPressed & kCancel) {
            g_SoundManager.PlaySfx(9);
            if (nameLength == 0) {
                state = 0x19;
                SetUpdateTimerCurrent(&stateTimer, 0);
            } else {
                --nameLength;
                SetNameChar(replayName, nameLength, ' ');
            }
        }
        break;

    case 0x1B:
        if (stateTimer.current < 10)
            break;
        if (!score.rejected)
            ReadNameDirections(nameCursor);
        if (g_PauseInputPressed & kConfirm) {
            if (!score.rejected) {
                const int key = nameCursor.value;
                if (key < 0x58) {
                    if (nameLength < 8) {
                        SetNameChar(replayName, nameLength, g_PauseNameChars[key]);
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                    } else {
                        SetNameChar(replayName, nameLength - 1, g_PauseNameChars[key]);
                    }
                } else if (key == 0x58) {
                    if (nameLength < 8) {
                        SetNameChar(replayName, nameLength, ' ');
                        ++nameLength;
                        if (nameLength >= 8)
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5A);
                    } else {
                        SetNameChar(replayName, nameLength - 1, ' ');
                    }
                } else if (key == 0x59) {
                    if (nameLength == 0)
                        break;
                    --nameLength;
                    SetNameChar(replayName, nameLength, ' ');
                } else if (key == 0x5A) {
                    char *entry = reinterpret_cast<char *>(g_Ow3ScoreFile->rankTables[g_RibGameState.route]);
                    entry += 0x16 + (g_RibGameState.rank * 10 + cursor.value) * 0x20;
                    strcpy(entry, replayName.text);
                    strcpy(g_Ow3ScoreFile->defaultName, replayName.text);
                    goto OpenStageClearMenu;
                }
                g_SoundManager.PlaySfx(7);
                break;
            }
        } else {
            if ((g_PauseInputPressed & kCancel) == 0)
                break;
            if (cursor.value >= 0) {
                if (nameLength != 0) {
                    g_SoundManager.PlaySfx(9);
                    --nameLength;
                SetNameChar(replayName, nameLength, ' ');
                }
                break;
            }
        }
    OpenStageClearMenu:
        menuVm = menuResource->CreateMenuVm(0x72);
        AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
        state = 0x18;
        cursor.count = 3;
        cursor.wraps = 1;
        SelectResultCursor(cursor, 0);
        g_AnmManager->StopVmById(menuVm, 3);
        g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
        break;

    case 0x1C:
        if (stateTimer.current < 12)
            break;
        reinterpret_cast<Ow21PauseMenu *>(this)->LeaveTo15();
        state = 0x1D;
        switch (cursor.value) {
        case 0:
            g_FrameEffectMode.SetMode558(4);
            break;
        case 1:
            g_FrameEffectMode.SetMode558(4);
            break;
        case 2:
            if (g_ScoreNameGameMode >= 16) {
                g_ScoreNameStageNames = g_ScoreNameNormalStages;
                g_ScoreNameGameMode = 16;
                g_ScoreNameGameModeShown = 16;
            }
            g_Sp4D33C0 = 10;
            break;
        }
        break;
    }
    return;


RefreshStageClearSelection:
    g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
}
} // namespace th128
