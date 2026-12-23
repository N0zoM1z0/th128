#include "PauseMenuUpdate.hpp"

#include "AnmHelpers.hpp"
#include "EffectBitmapHelpers.hpp"
#include "HelpInf.hpp"
#include "OpusWave02.hpp"
#include "OpusWave03.hpp"
#include "OpusWave09.hpp"
#include "ReplayInitBatch.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "UpdateTimer.hpp"
#include <stdio.h>
#include <string.h>

namespace th128 {
extern unsigned int g_PauseInputRepeat;   // 0x004DB000
extern unsigned int g_PauseInputPressed;  // 0x004DB004
extern EffMode558 g_FrameEffectMode;      // 0x004D2E68

extern const char g_PauseNameChars[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";

namespace {
const unsigned int kPauseConfirm = 0x80201;
const unsigned int kPauseCancel = 0x102;

__forceinline bool PauseDirectionPressed(unsigned char mask) {
    return (reinterpret_cast<const unsigned char &>(g_PauseInputPressed) & mask) ||
           (reinterpret_cast<const unsigned char &>(g_PauseInputRepeat) & mask);
}

__forceinline void ClampCursor(MenuCursor &cursor, int selection) {
    if (cursor.count != 0)
        cursor.value = (selection >= cursor.count) ? cursor.count - 1 : (selection < 0 ? 0 : selection);
    else
        cursor.value = selection;
}

__forceinline void StopMenuChild(AnmId &root, int script, AnmId &child) {
    const unsigned int *id = AnmHelpers::FindChildIdByIdPtr(&child.id, &root, script);
    g_AnmManager->StopVmById(*reinterpret_cast<const AnmId *>(id), 6);
}
} // namespace

void PauseMenuUpdate::Tick() {
    char filename[64];
    AnmId retryChild;
    AnmId saveChild;
    AnmId helpChild;
    AnmId quitChild;
    AnmId quitHotkeyChild;
    AnmId retryHotkeyChild;
    AnmId confirmChild;
    AnmId rejectChild;
    AnmId cancelChild;
    switch (state) {
    case 1:
        if (stateTimer.current >= 10) {
            state = 3;
            cursor.count = 5;
            if (g_Ow9Gameplay->isReplay != 0) {
                cursor.disabled[cursor.disabledCount] = 2;
                cursor.disabledCount++;
            }
            cursor.wraps = 1;
            ClampCursor(cursor, 0);
            g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
            isGameOver = 0;
        }
        break;

    case 2:
        if (stateTimer.current >= 10) {
            cursor.count = 5;
            state = 3;
            int &disabledCount = cursor.disabledCount;
            int *disabled = cursor.disabled;
            disabled[disabledCount] = 3;
            ++disabledCount;
            disabled[disabledCount] = 2;
            ++disabledCount;
            disabled[disabledCount] = 0;
            ++disabledCount;
            cursor.wraps = 1;
            ClampCursor(cursor, 1);
            const AnmId id = menuVm;
            g_AnmManager->StopVmById(id, (short)(cursor.value + 7));
            isGameOver = 1;
        }
        break;

    case 3:
        {
            MenuCursor &choice = cursor;
            choice.previous = choice.value;
            if (PauseDirectionPressed(0x10)) {
                choice.Move(-1);
            }
            if (PauseDirectionPressed(0x20)) {
                choice.Move(1);
            }
            if (choice.previous != choice.value) {
                g_AnmManager->StopVmById(menuVm, (short)(choice.value + 7));
                g_SoundManager.PlaySfx(10);
            }
        }
        if (g_PauseInputPressed & kPauseConfirm) {
            g_SoundManager.PlaySfx(7);
            switch (cursor.value) {
            case 0:
                g_AnmManager->StopVmById(backgroundVm, 1);
                g_AnmManager->StopVmById(menuVm, 1);
                state = 4;
                break;
            case 1:
                StopMenuChild(menuVm, 0x58, retryChild);
                state = (g_Ow9Gameplay->isReplay != 0) ? 4 : 5;
                break;
            case 2:
                StopMenuChild(menuVm, 0x59, saveChild);
                state = 7;
                break;
            case 3:
                StopMenuChild(menuVm, 0x79, helpChild);
                state = 12;
                break;
            case 4:
                StopMenuChild(menuVm, 0x5a, quitChild);
                state = 5;
                state = (g_Ow9Gameplay->isReplay != 0) ? 4 : 5;
                break;
            }
            SetUpdateTimerCurrent(&stateTimer, 0);
        }
        if (isGameOver == 0 && (g_PauseInputPressed & 0x200000)) {
            g_SoundManager.PlaySfx(7);
            StopMenuChild(menuVm, 0x5a, quitHotkeyChild);
            state = 4;
            SetUpdateTimerCurrent(&stateTimer, 0);
            ClampCursor(cursor, 4);
            g_AnmManager->StopVmById(backgroundVm, 1);
        }
        if (g_PauseInputPressed & 0x10000) {
            g_SoundManager.PlaySfx(7);
            StopMenuChild(menuVm, 0x58, retryHotkeyChild);
            state = 4;
            SetUpdateTimerCurrent(&stateTimer, 0);
            ClampCursor(cursor, 1);
        }
        if (isGameOver == 0 && (g_PauseInputPressed & 0x100)) {
            goto esc_resume;
        }
        break;

    case 5:
    case 7:
        if (stateTimer.current >= 20) {
            if (stateTimer.current == 20) {
                cursor.Push();
                cursor.count = 2;
                cursor.wraps = 1;
                ClampCursor(cursor, 1);
                g_AnmManager->StopVmById(menuVm, 14);
            }
            if (stateTimer.current >= 30) {
                if (stateTimer.current == 30) {
                    g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 15));
                }
                {
                    MenuCursor &choice = cursor;
                    choice.previous = choice.value;
                    if (PauseDirectionPressed(0x10)) {
                        choice.Move(-1);
                    }
                    if (PauseDirectionPressed(0x20)) {
                        choice.Move(1);
                    }
                    if (choice.previous != choice.value) {
                        g_AnmManager->StopVmById(menuVm, (short)(choice.value + 15));
                        g_SoundManager.PlaySfx(10);
                    }
                }
                if (g_PauseInputPressed & kPauseConfirm) {
                    switch (cursor.value) {
                    case 0:
                        StopMenuChild(menuVm, 0x61, confirmChild);
                        state = (state == 7) ? 8 : 6;
                        g_SoundManager.PlaySfx(7);
                        break;
                    case 1:
                        StopMenuChild(menuVm, 0x62, rejectChild);
                        state = 6;
                        g_SoundManager.PlaySfx(9);
                        break;
                    }
                    SetUpdateTimerCurrent(&stateTimer, 0);
                }
                if (g_PauseInputPressed & kPauseCancel) {
                    g_SoundManager.PlaySfx(9);
                    switch (cursor.value) {
                    case 0:
                        ClampCursor(cursor, 1);
                        g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 15));
                        break;
                    case 1:
                        StopMenuChild(menuVm, 0x62, cancelChild);
                        state = 6;
                        SetUpdateTimerCurrent(&stateTimer, 0);
                        break;
                    }
                }
                if (g_PauseInputPressed & 0x100) {
                esc_resume:
                    ClampCursor(cursor, 0);
                    g_AnmManager->StopVmById(backgroundVm, 1);
                    g_AnmManager->StopVmById(menuVm, 1);
                    state = 4;
                    SetUpdateTimerCurrent(&stateTimer, 0);
                }
            }
        }
        break;

    case 9:
        if (stateTimer.current >= 10) {
            {
            MenuCursor &choice = cursor;
            choice.previous = choice.value;
            if (PauseDirectionPressed(0x10)) {
                choice.Move(-1);
            }
            if (PauseDirectionPressed(0x20)) {
                choice.Move(1);
            }
            if (choice.previous != choice.value) {
                g_SoundManager.PlaySfx(10);
            }
            }
            if (g_PauseInputPressed & kPauseConfirm) {
                state = 10;
                SetUpdateTimerCurrent(&stateTimer, 0);
                ClampCursor(nameCursor, 0);
                nameCursor.count = 0x5b;
                nameCursor.wraps = 1;
                if (replayClearEligible != 0 && !(g_RibGameState.flags & 0x10))
                    Ow2StampReplayStage(1);
                else
                    Ow2StampReplayStage(0);
                strcpy(replayName.text, g_Ow3ScoreFile->defaultName);
                nameLength = 0;
                if (strcmp(replayName.text, "        ") != 0) {
                    nameCursor.Move(-1);
                }
                int len = 8;
                while (len > 0 && replayName.text[len - 1] == ' ') {
                    --len;
                }
                nameLength = len;
                g_SoundManager.PlaySfx(7);
            } else if (g_PauseInputPressed & kPauseCancel) {
                state = 15;
                SetUpdateTimerCurrent(&stateTimer, 0);
                cursor.Pop();
                cursor.count = 5;
                cursor.wraps = 1;
                g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
                ReplayManagerView **slot = replaySlots;
                int remaining = 25;
                do {
                    ReleaseReplayManager(*slot);
                    *slot = 0;
                    ++slot;
                } while (--remaining != 0);
                state = 4;
                ClampCursor(cursor, 1);
                SetUpdateTimerCurrent(&stateTimer, 0);
                g_SoundManager.PlaySfx(9);
            }
        }
        break;

    case 10:
        if (stateTimer.current >= 10) {
            nameCursor.previous = nameCursor.value;
            if (PauseDirectionPressed(0x10)) {
                nameCursor.Move(-13);
            }
            if (PauseDirectionPressed(0x20)) {
                nameCursor.Move(13);
            }
            if (PauseDirectionPressed(0x40)) {
                const int selected = nameCursor.value;
                if (selected % 13 != 0)
                    nameCursor.Move(-1);
                else
                    nameCursor.Move(12);
            }
            if (PauseDirectionPressed(0x80)) {
                const int selected = nameCursor.value;
                if (selected % 13 != 12)
                    nameCursor.Move(1);
                else
                    nameCursor.Move(-12);
            }
            if (nameCursor.previous != nameCursor.value) {
                g_SoundManager.PlaySfx(10);
            }
            if (g_PauseInputPressed & kPauseConfirm) {
                int sel = nameCursor.value;
                if (sel < 0x58) {
                    if (nameLength < 8) {
                        replayName.text[nameLength] = g_PauseNameChars[sel];
                        ++nameLength;
                        if (nameLength >= 8) {
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5a);
                        }
                    } else {
                        replayName.text[nameLength - 1] = g_PauseNameChars[sel];
                    }
                    g_SoundManager.PlaySfx(7);
                } else if (sel == 0x58) {
                    if (nameLength < 8) {
                        replayName.text[nameLength] = ' ';
                        ++nameLength;
                        if (nameLength >= 8) {
                            reinterpret_cast<EffCursorMini &>(nameCursor).ClampSet(0x5a);
                        }
                    } else {
                        replayName.text[nameLength - 1] = ' ';
                    }
                    g_SoundManager.PlaySfx(7);
                } else if (sel == 0x59) {
                    if (nameLength != 0) {
                        --nameLength;
                        replayName.text[nameLength] = ' ';
                        g_SoundManager.PlaySfx(9);
                    }
                    break;
                } else if (sel == 0x5a) {
                    g_SoundManager.PlaySfx(18);
                    sprintf(filename, "th128_%.2d.rpy", cursor.value + 1);
                    ReleaseReplayManager(replaySlots[cursor.value]);
                    replayName.SaveReplay(filename, 1);
                    const int slot = cursor.value;
                    replaySlots[slot] = LoadReplaySlot(filename);
                    state = 9;
                    SetUpdateTimerCurrent(&stateTimer, 0);
                    strcpy(g_Ow3ScoreFile->defaultName, replayName.text);
                    break;
                } else {
                    g_SoundManager.PlaySfx(7);
                }
            }
            if (g_PauseInputPressed & kPauseCancel) {
                g_SoundManager.PlaySfx(9);
                if (nameLength == 0) {
                    state = 9;
                    SetUpdateTimerCurrent(&stateTimer, 0);
                } else {
                    --nameLength;
                    replayName.text[nameLength] = ' ';
                }
            }
        }
        break;

    case 6:
        if (stateTimer.current >= 20) {
            switch (cursor.value) {
            case 0:
                g_AnmManager->StopVmById(menuVm, 1);
                state = 4;
                cursor.Pop();
                break;
            case 1:
                cursor.Pop();
                g_AnmManager->StopVmById(menuVm, (short)(cursor.value + 7));
                state = 3;
                break;
            }
            SetUpdateTimerCurrent(&stateTimer, 0);
        }
        break;

    case 8:
        if (stateTimer.current >= 20) {
            state = 9;
            SetUpdateTimerCurrent(&stateTimer, 0);
            AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
            cursor.Push();
            cursor.count = 25;
            cursor.wraps = 1;
            ClampCursor(cursor, 0);
            int i = 1;
            ReplayManagerView **slot = replaySlots;
            for (; i <= 25; ++i, ++slot) {
                sprintf(filename, "th128_%.2d.rpy", i);
                *slot = LoadReplaySlot(filename);
            }
        }
        break;

    case 4:
        if (stateTimer.current >= 12) {
            int sel = cursor.value;
            state = 0;
            switch (sel) {
            case 0:
                reinterpret_cast<Ow9PauseMenu *>(this)->Resume();
                break;
            case 1:
                g_AnmManager->StopVmById(backgroundVm, 1);
                g_AnmManager->StopVmById(menuVm, 1);
                g_FrameEffectMode.SetMode558(4);
                break;
            case 4:
                g_AnmManager->StopVmById(backgroundVm, 1);
                g_AnmManager->StopVmById(menuVm, 1);
                g_Sp4D33C0 = (g_Ow9Gameplay->isReplay != 0) ? 11 : 10;
                break;
            }
        }
        break;

    case 12:
        if (stateTimer.current == 20) {
            AnmHelpers::ClearVisibleBitByIdPtr(&menuVm);
            HelpInf::Create();
        }
        if (g_HelpInf != 0 && g_HelpInf->exitRequested != 0) {
            HelpInf::Destroy();
            state = 3;
            SetUpdateTimerCurrent(&stateTimer, 0);
            AnmHelpers::SetVisibleBitByIdPtr(&menuVm);
        }
        break;

    case 11:
        break;
    }
}

} // namespace th128
