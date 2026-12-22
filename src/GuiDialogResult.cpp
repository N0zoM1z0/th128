#include "GuiDialogConstruction.hpp"
#include "GuiStageCleanup.hpp"
#include "GameThreadHelpers.hpp"
#include "LowFpuWaveB.hpp"
#include "MenuAnmResource.hpp"
#include "OpusWave04.hpp"
#include "OpusWave08.hpp"
#include "ReplayInitBatch.hpp"
#include "SupervisorPauseHelpers.hpp"
#include <string.h>

namespace th128 {
namespace {
struct DialogueResultMenu {
    unsigned int flags;
    int mode;
    unsigned char unknown08[8];
    ZunTimer timer10;
    ZunTimer timer24;
    unsigned char unknown38[0x1E8 - 0x38];
    AnmId replayStatusVm;
    AnmId resultVm;
    unsigned int unknown1F0;
    int active;
    unsigned char unknown1F8[8];
    int savedInputMode;
    unsigned char unknown204[0x2D8 - 0x204];
    float savedTimeScale;
    AnmResource *resource;
};

typedef char ResultMenuTimers[(offsetof(DialogueResultMenu, timer10) == 0x10 &&
                              offsetof(DialogueResultMenu, timer24) == 0x24) ? 1 : -1];
typedef char ResultMenuFields[(offsetof(DialogueResultMenu, replayStatusVm) == 0x1E8 &&
                              offsetof(DialogueResultMenu, resultVm) == 0x1EC &&
                              offsetof(DialogueResultMenu, savedTimeScale) == 0x2D8 &&
                              sizeof(DialogueResultMenu) == 0x2E0) ? 1 : -1];

inline AnmVm *ResolveReplayFrame(DialogueResultMenu &menu, AnmId id)
{
    AnmManager *manager = g_AnmManager;
    menu.resultVm = id;
    return manager->GetVmById(id);
}

inline void ResetResultTimer(ZunTimer &timer)
{
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

// 0x00439FD0: use the menu VM's sprite rectangle to reserve a capture slot.
void __stdcall ReserveMenuVmCapture(AnmId id)
{
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm == NULL)
        id.id = 0;
    const AnmFileEntry *sprite = vm->anmFileEntry;
    // Snapshot the texture index before converting the rectangle.
    int texture;
    memcpy(&texture, &sprite->textureIndex, sizeof(texture));
    reinterpret_cast<SpCaptureMgr *>(g_AnmManager)->AllocSlot(vm->resource->fileId,
        texture, (int)sprite->left, (int)sprite->top,
        (int)sprite->spriteWidth, (int)sprite->spriteHeight);
}

// 0x00438170: enter the dialogue result screen, or return from a replay.
void BeginDialogueResultScreen()
{
    DialogueResultMenu *menu = reinterpret_cast<DialogueResultMenu *>(g_SpPauseMgr);
    reinterpret_cast<LfbPlayTimeObj &>(g_RibGameState).AccumulatePlayTime();
    GtGameThread *game = g_GtGameThread;
    if (game->isReplay == 1) {
        g_Sp4D33C0 = (g_Sp4D33F8 & 0x2000U) ? 2 : 4;
        return;
    }

    menu->mode = 0x17;
    ResetResultTimer(menu->timer10);
    ResetResultTimer(menu->timer24);
    game->flags60 |= 0x10;
    AnmResource *resource;
    memcpy(&resource, &g_GuiDialogResource, sizeof(resource));
    menu->resultVm = static_cast<MenuAnmResource *>(resource)->CreateMenuVm(0x4B);
    ReserveMenuVmCapture(menu->resultVm);
    menu->resource = g_GuiStageState->resource;

    Ow8PlayBgmFile(0, "bgm/th128_08.wav");
    if (g_Ow8SoundFlags & 0x10)
        g_SoundManager.EnqueueBgmCommand(4, 0, "dummy");
    g_SoundManager.EnqueueBgmCommand(2, 0, "dummy");
    g_Ow8ScoreFile->bgmHeard[9] = 1;
    menu->active = 1;
    menu->savedTimeScale = g_TimeScale;
    g_TimeScale = 1.0f;
    menu->savedInputMode = g_Gt4D59E8;
    g_Gt4D59E8 = 1;
}

// 0x00437050: enter the replay-end menu and freeze the gameplay scene.
void Ow4EndReplayPlayback()
{
    DialogueResultMenu *menu = reinterpret_cast<DialogueResultMenu *>(g_SpPauseMgr);
    menu->mode = 2;
    ResetResultTimer(menu->timer10);
    ResetResultTimer(menu->timer24);
    g_GtGameThread->flags60 |= 0x10;

    AnmVm *vm = ResolveReplayFrame(*menu,
        static_cast<MenuAnmResource *>(g_GuiDialogResource)->CreateMenuVm(75));
    const AnmFileEntry &sprite = *vm->anmFileEntry;
    reinterpret_cast<SpCaptureMgr *>(g_AnmManager)->AllocSlot(vm->resource->fileId,
        sprite.textureIndex, (int)sprite.left, (int)sprite.top,
        (int)sprite.spriteWidth, (int)sprite.spriteHeight);

    AnmResource *resource = g_GuiStageState->resource;
    menu->resource = resource;
    menu->replayStatusVm = static_cast<MenuAnmResource *>(resource)->CreateMenuVm(101);
    g_AnmManager->StopVmById(menu->replayStatusVm, 3);
    GtStopAllSoundBuffers();
    g_SoundManager.EnqueueBgmCommand(6, 0, "Pause");

    menu->savedTimeScale = g_TimeScale;
    // Snapshot the input latch before freezing the game clock.
    int inputMode;
    memcpy(&inputMode, &g_Gt4D59E8, sizeof(inputMode));
    g_TimeScale = 1.0f;
    menu->savedInputMode = inputMode;
    g_Gt4D59E8 = 0;
}

// 0x00438030: a recorded stage has finished; open the menu that offers to save
// the replay, or leave playback when the run was itself a replay.
void FinishRecordedStage()
{
    DialogueResultMenu *menu = reinterpret_cast<DialogueResultMenu *>(g_SpPauseMgr);
    reinterpret_cast<LfbPlayTimeObj &>(g_RibGameState).AccumulatePlayTime();
    GtGameThread *game = g_GtGameThread;
    if (game->isReplay == 1) {
        g_Sp4D33C0 = (g_Sp4D33F8 & 0x2000U) ? 2 : 4;
        return;
    }

    menu->mode = (g_RibGameState.flags & 0x10) != 0 ? 23 : 14;
    ResetResultTimer(menu->timer10);
    ResetResultTimer(menu->timer24);
    game->flags60 |= 0x10;

    menu->resultVm = static_cast<MenuAnmResource *>(g_GuiDialogResource)->CreateMenuVm(75);
    ReserveMenuVmCapture(menu->resultVm);

    menu->resource = g_GuiStageState->resource;
    GtStopAllSoundBuffers();
    g_SoundManager.EnqueueBgmCommand(6, 0, "Pause");

    menu->active = 0;
    menu->savedTimeScale = g_TimeScale;
    g_TimeScale = 1.0f;
    menu->savedInputMode = g_Gt4D59E8;
    g_Gt4D59E8 = 1;
}
} // namespace th128
