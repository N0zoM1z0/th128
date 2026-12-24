#include "PauseMenuFrame.hpp"

#include "AnmResource.hpp"
#include "AnmVm.hpp"
#include "GameThreadHelpers.hpp"
#include "GuiStageCleanup.hpp"
#include "LowFpuWaveB.hpp"
#include "MenuAnmResource.hpp"
#include "OpusWave09.hpp"
#include "OpusWave19.hpp"
#include "ReplayInitBatch.hpp"
#include "SupervisorPauseHelpers.hpp"

namespace th128 {
extern unsigned int g_PauseInputPressed;
extern AnmResource *g_GuiDialogResource; // 0x004D33F0

namespace {
__forceinline void AdvanceMenuTimer(ZunTimer &timer)
{
    int current = timer.current;
    float *const speed = timer.gameSpeed;
    timer.previous = current;
    if (*speed > static_cast<double>(0.99f) && *speed < 1.01f) {
        float next = timer.currentF + 1.0f;
        timer.current = current + 1;
        timer.currentF = next;
    } else {
        const float next = *speed + timer.currentF;
        timer.currentF = next;
        timer.current = static_cast<int>(next);
    }
}

__forceinline void ResetMenuTimer(ZunTimer &timer)
{
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

int PauseMenuFrame::DispatchFrame()
{
    switch (state) {
    case 0:
        if ((g_RibGameState.flags & 0x20U) == 0 &&
            ((g_PauseInputPressed & 0x100U) != 0 || (g_Sp4D33F8 & 0x10U) != 0) &&
            SpGameThread::IsNode08Flag1() && g_SpGameThread->field14 >= 30) {
            Open();
        }
        break;
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 0xA: case 0xB: case 0xC:
        Tick();
        break;
    case 0xD: case 0xE: case 0xF: case 0x10: case 0x11:
    case 0x12: case 0x13: case 0x14: case 0x15:
        TickGameOver();
        break;
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
        TickStageClear();
        break;
    }
    AdvanceMenuTimer(stateTimer);
    AdvanceMenuTimer(secondaryTimer);
    return 1;
}

void PauseMenuFrame::Open()
{
    reinterpret_cast<LfbPlayTimeObj &>(g_RibGameState).AccumulatePlayTime();
    state = 1;
    ResetMenuTimer(stateTimer);
    ResetMenuTimer(secondaryTimer);
    g_Ow9Gameplay->flags |= 0x10U;

    backgroundVm = static_cast<MenuAnmResource *>(g_GuiDialogResource)->CreateMenuVm(0x4B);
    AnmVm *vm = g_AnmManager->GetVmById(backgroundVm);
    const AnmFileEntry &sprite = *vm->anmFileEntry;
    reinterpret_cast<SpCaptureMgr *>(g_AnmManager)->AllocSlot(vm->resource->fileId,
        sprite.textureIndex, static_cast<int>(sprite.left), static_cast<int>(sprite.top),
        static_cast<int>(sprite.spriteWidth), static_cast<int>(sprite.spriteHeight));

    menuResource = static_cast<MenuAnmResource *>(g_GuiStageState->resource);
    AnmId options;
    if (g_Ow9Gameplay->isReplay)
        options = menuResource->CreateMenuVm(0x64);
    else
        options = menuResource->CreateMenuVm(0x63);
    menuVm = options;
    g_AnmManager->StopVmById(options, 3);
    GtStopAllSoundBuffers();
    g_SoundManager.PlaySfx(14);
    g_SoundManager.EnqueueBgmCommand(6, 0, "Pause");

    savedTimeScale = g_TimeScale;
    const int inputMode = g_Ow9InputMode;
    g_TimeScale = 1.0f;
    savedInputMode = inputMode;
    g_Ow9InputMode = 0;
    if (g_Ow9Gui->panel != 0)
        Oc1HideGuiAnms(g_Ow9Gui->panel);
}

int __fastcall Ow19PairCalc(void *arg)
{
    return static_cast<PauseMenuFrame *>(arg)->DispatchFrame();
}
} // namespace th128
