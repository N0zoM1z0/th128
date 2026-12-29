#include "EndingScript.hpp"
#include "EndingMeshHelpers.hpp"
#include "AnmHelpers.hpp"
#include "AnmText.hpp"
#include "UpdateTimer.hpp"
#include "EnemyEclHelpers.hpp"
#include "TinyWave01.hpp"
#include "OpusWave08.hpp"
#include "OpusWave10.hpp"
#include "PauseVmCreation.hpp"
#include "SoundManager.hpp"
#include <string.h>
extern int g_Difficulty;
namespace th128 {
namespace {
inline int Argument(const EndingInstruction *instruction, int index) {
    return reinterpret_cast<const int *>(instruction + 1)[index];
}
inline const char *Payload(const EndingInstruction *instruction) {
    return reinterpret_cast<const char *>(instruction + 1);
}
inline const EndingInstruction *Next(const EndingInstruction *instruction) {
    return reinterpret_cast<const EndingInstruction *>(Payload(instruction) + instruction->payloadSize);
}
inline void ResetScriptTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
inline AnmTextVmView *TextVm(AnmId &id) {
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm == NULL) id.id = 0;
    return reinterpret_cast<AnmTextVmView *>(vm);
}

}
unsigned int LoadEndingImage(EndingScriptState *context) {
    EndingScriptView *state = reinterpret_cast<EndingScriptView *>(context);
    state->resources[state->imageSlot] = AnmManager::PreloadAnm(state->imageSlot + 32, state->imageName);
    state->flags &= ~4U;
    EndingGuiView *gui = g_EndingGui;
    g_AnmManager->StopVmById(gui->vm, 1);
    gui->vm.id = 0;
    return 0;
}
unsigned int LoadEndingImageFromGlobal() {
    EndingScriptView *state = reinterpret_cast<EndingScriptView *>(g_EndMgr->sub);
    state->resources[state->imageSlot] = AnmManager::PreloadAnm(state->imageSlot + 32, state->imageName);
    state->flags &= ~4U;
    EndingGuiView *gui = g_EndingGui;
    g_AnmManager->StopVmById(gui->vm, 1);
    gui->vm.id = 0;
    return 0;
}
unsigned int EndingImageLoadThread() {
    EndingScriptView *state = reinterpret_cast<EndingScriptView *>(g_EndMgr->sub);
    state->resources[state->imageSlot] = AnmManager::PreloadAnm(state->imageSlot + 32, state->imageName);
    state->flags &= ~4U;
    EndingGuiView *gui = g_EndingGui;
    g_AnmManager->StopVmById(gui->vm, 1);
    gui->vm.id = 0;
    return 0;
}

static __forceinline void DrawEndingLine(EndingScriptView &state, AnmId &slot)
{
    const AnmId id = slot;
    AnmVm *resolved = g_AnmManager->GetVmById(id);
    if (resolved == NULL)
        slot.id = 0;
    AnmTextVmView *vm = reinterpret_cast<AnmTextVmView *>(resolved);
    const char *message = Tw1DecryptString(Payload(state.instruction));
    vm->DrawTextAt(state.color, 0, 4, 0, 0, message);
    const AnmId drawn = slot;
    g_AnmManager->StopVmById(drawn, 2);
}
static __forceinline void DrawCurrentEndingLine(EndingScriptView &state)
{
    const AnmId id = state.textVms[state.line];
    AnmVm *resolved = g_AnmManager->GetVmById(id);
    if (resolved == NULL)
        state.textVms[state.line].id = 0;
    AnmTextVmView *vm = reinterpret_cast<AnmTextVmView *>(resolved);
    const char *message = Tw1DecryptString(Payload(state.instruction));
    vm->DrawTextAt(state.color, 0, 4, 0, 0, message);
    const AnmId drawn = state.textVms[state.line];
    g_AnmManager->StopVmById(drawn, 2);
}

static __forceinline void ClearEndingText(AnmId (&slots)[5])
{
    for (int i = 0; i < 5; ++i) {
        TextVm(slots[i])->DrawTextAt(0xFFFFFF, 0, 4, 0, 0, " ");
        g_AnmManager->StopVmById(slots[i], 3);
    }
}

static __forceinline void FinishEndingWait(EndingScriptView &state)
{
    SetUpdateTimerCurrent(&state.waitTimer, 0);
    state.line = 0;
    g_End4D2AD4 = 0;
}

int __stdcall AdvanceEndingScript(EndingScriptState *context) {
    EndingScriptView *state = reinterpret_cast<EndingScriptView *>(context);
    if (state->flags & 4) return 0;
    if ((g_EndingPressedInput & 0x200) || (g_EndingPressedInput & 1)) state->flags |= 8;
    while (state->instructionTimer.current >= state->instruction->frame) {
        switch (state->instruction->opcode) {
        case 0:
            return -1;
        case 3:
            if (state->line == 0) {
                ClearEndingText(state->textVms);
                DrawEndingLine(*state, state->textVms[0]);
                ++state->line;
            } else {
                DrawCurrentEndingLine(*state);
                if (++state->line >= 5) state->line = 0;
            }
            break;
        case 4:
            for (int i = 0; i < 5; ++i) g_AnmManager->StopVmById(state->textVms[i], 3);
            break;
        case 5:
            if (state->waitTimer.current <= 0)
                SetUpdateTimerCurrent(&state->waitTimer, Argument(state->instruction, 0));
            state->waitTimer.Add(-1.0f);
            if (Argument(state->instruction, 0) < 0) SetUpdateTimerCurrent(&state->waitTimer, 999);
            if ((g_EndingPressedInput & 0x80201) || state->waitTimer.current <= 0) {
                g_SoundManager.PlaySfx(0);
                SetUpdateTimerCurrent(&state->waitTimer, 0);
            } else {
                if ((g_EndMgr->flags20 & 1) || !(state->flags & 8) ||
                    (EclGetKeyHoldFrames(9) < 20U && EclGetKeyHoldFrames(0) < 20U) ||
                    state->waitTimer.current % 6 != 0) return 0;
                SetUpdateTimerCurrent(&state->waitTimer, 0);
            }
            break;
        case 6: {
            ZunTimer &timer = state->waitTimer;
            if (timer.current <= 0)
                SetUpdateTimerCurrent(&timer, Argument(state->instruction, 0));
            timer.Add(-1.0f);
            if (!(g_EndingPressedInput & 0x80201) && timer.current > 0) {
                if ((g_EndMgr->flags20 & 1) || !(state->flags & 8) ||
                    (EclGetKeyHoldFrames(9) < 20U && EclGetKeyHoldFrames(0) < 20U) ||
                    timer.current % 6 != 0) return 0;
                FinishEndingWait(*state);
                break;
            }
            g_SoundManager.PlaySfx(0);
            FinishEndingWait(*state);
            break;
        }
        case 7: {
            EnsurePauseVm(480.0f, 392.0f);
            const int slot = Argument(state->instruction, 0) + 32;
            if (slot >= 0) g_AnmManager->ReleaseAnm(slot);
            state->flags |= 4;
            state->imageName = Payload(state->instruction) + 4;
            state->imageSlot = Argument(state->instruction, 0);
            // The observed worker entry has no arguments and reads the global owner.
            state->thread.Start(reinterpret_cast<ThreadStartRoutine>(&EndingImageLoadThread), context);
            state->instruction = Next(state->instruction);
            return 0;
        }
        case 8: {
            AnmHelpers::DeleteVmByIdPtr(&state->imageVms[Argument(state->instruction, 0)]);
            AnmId created = state->resources[Argument(state->instruction, 1)]->CreateVmByScript(
                Argument(state->instruction, 2), NULL, 23, 0);
            state->imageVms[Argument(state->instruction, 0)] = created;
            break;
        }
        case 15: {
            if (g_Difficulty == 1) {
                AnmHelpers::DeleteVmByIdPtr(&state->imageVms[Argument(state->instruction, 0)]);
                AnmId created = state->resources[Argument(state->instruction, 1)]->CreateVmByScript(
                    Argument(state->instruction, 2), NULL, 23, 0);
                state->imageVms[Argument(state->instruction, 0)] = created;
            }
            break;
        }
        case 16: {
            if (g_Difficulty == 2) {
                AnmHelpers::DeleteVmByIdPtr(&state->imageVms[Argument(state->instruction, 0)]);
                AnmId created = state->resources[Argument(state->instruction, 1)]->CreateVmByScript(
                    Argument(state->instruction, 2), NULL, 23, 0);
                state->imageVms[Argument(state->instruction, 0)] = created;
            }
            break;
        }
        case 17: {
            if (g_Difficulty == 3) {
                AnmHelpers::DeleteVmByIdPtr(&state->imageVms[Argument(state->instruction, 0)]);
                AnmId created = state->resources[Argument(state->instruction, 1)]->CreateVmByScript(
                    Argument(state->instruction, 2), NULL, 23, 0);
                state->imageVms[Argument(state->instruction, 0)] = created;
            }
            break;
        }
        case 9:
            state->color = Argument(state->instruction, 0);
            break;
        case 10:
            Ow8PlayBgmFile(0, Payload(state->instruction));
            Ow8BgmPlayHeard(0, 8);
            break;
        case 11:
            Ow8BgmFadeOut(3.0f);
            state->flags &= ~1U;
            break;
        case 12: {
            for (int i = 0; i < 5; ++i) AnmHelpers::DeleteVmByIdPtr(&state->textVms[i]);
            unsigned char *file = static_cast<unsigned char *>(EndMgr::LoadFile(Payload(state->instruction)));
            if (file == NULL) return -1;
            memset(state, 0, sizeof(*state));
            state->instruction = reinterpret_cast<const EndingInstruction *>(file + *reinterpret_cast<unsigned int *>(file + 4));
            ResetScriptTimer(state->timer);
            ResetScriptTimer(state->instructionTimer);
            ResetScriptTimer(state->waitTimer);
            state->flags |= 2;
            state->color = 0xFFFFFF;
            continue;
        }
        case 13:
            Ow10CreateScreenEffect(0, Argument(state->instruction, 0), 0, 0, 0, 75);
            break;
        case 14:
            Ow10CreateScreenEffect(5, Argument(state->instruction, 0), 0, 0, 0, 75);
            break;
        default:
            break;
        }
        state->instruction = Next(state->instruction);
    }
    ZunTimer &timer = state->instructionTimer;
    int current = timer.current;
    const float *speed = timer.gameSpeed;
    timer.previous = current;
    if (*speed > (double)0.99f && *speed < 1.01f) {
        timer.current = ++current;
        timer.currentF = (float)(1.0 + timer.currentF);
    } else {
        const float &fractionalFrame = timer.currentF;
        const float next = fractionalFrame + *speed;
        timer.currentF = next;
        timer.current = (int)next;
    }
    return 0;
}
}
