#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiInf.hpp"
#include "CleanBatchD.hpp"
#include "CoreMath.hpp"
#include "GameThreadFrame.hpp"
#include "GuiStageCleanup.hpp"
#include "OpusWave02.hpp"
#include "PlayerStageReset.hpp"
#include "ReplayInitBatch.hpp"
#include "Supervisor.hpp"
#include "ZeroCallMedium.hpp"

namespace th128 {
namespace {
struct StageGuiResetView
{
    unsigned int unknown000[2];
    ChainElem *calc;                             // +0x0008
    ChainElem *draw;                             // +0x000C
    AnmVm lifeVms[8];                            // +0x0010
    AnmVm bombVms[8];                            // +0x2750
    AnmVm frameVm;                               // +0x4E90
    AnmVm asciiVm;                               // +0x5378
    unsigned char unknown5860[0x58C4 - 0x5860];
    AnmId bannerId;                              // +0x58C4
    unsigned char unknown58C8[0x58DC - 0x58C8];
    AnmId meterId;                               // +0x58DC
    unsigned char unknown58E0[0x58F4 - 0x58E0];
    ChainElem *extra;                            // +0x58F4
    unsigned char unknown58F8[0x5904 - 0x58F8];
    GuiRowState rows[3];                         // +0x5904
    unsigned char unknown5A00[0x5A30 - 0x5A00];
    AnmId rankId;                                // +0x5A30
    AnmResource *resource;                       // +0x5A34
};
typedef char StageGuiBombs[(offsetof(StageGuiResetView, bombVms) == 0x2750) ? 1 : -1];
typedef char StageGuiAsciiVm[(offsetof(StageGuiResetView, asciiVm) == 0x5378) ? 1 : -1];
typedef char StageGuiResource[(offsetof(StageGuiResetView, resource) == 0x5A34) ? 1 : -1];
typedef char StageResetPlayerResource[(offsetof(PlayerStageResetState, resource) == 0x10) ? 1 : -1];

__forceinline void EnableChain(ChainElem *elem)
{
    if (elem != 0)
        elem->flags |= 2;
}

__forceinline void GroundPosition(ZunVec3 &position, ZunVec2 horizontal)
{
    position.x = horizontal.x;
    position.y = horizontal.y;
    position.z = 0.0f;
}

__forceinline unsigned int SpawnGuiVm(AnmResource *resource, int script)
{
    g_Supervisor.EnterCriticalSection(9);
    ++resource->activeVmCount;
    AnmVm *const vm = AllocateAnmVm();
    struct WorldCreateResult
    {
        AnmId registration;
        ZunVec3 origin;
    } result;
    const ZunVec2 ground = {0.0f, 0.0f};
    GroundPosition(result.origin, ground);
    vm->stateFlags |= 2u;
    vm->scriptState = 23;
    vm->position = result.origin;
    resource->BindVmScript(vm, script);
    result.registration = vm->RegisterWorldVmAtTail();
    const unsigned int id = result.registration.id;
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

__forceinline AnmVm *FindVm(AnmManager *manager, unsigned int id)
{
    if (id != 0)
    {
        for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next)
            if (node->vm->id == id)
                return node->vm;
        for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next)
            if (node->vm->id == id)
                return node->vm;
    }
    return 0;
}

__forceinline void SendInterrupt(AnmVm *vm, short interrupt)
{
    if (vm->stopCallback != 0)
        vm->stopCallback(vm, interrupt);
    vm->currentFrame = interrupt;
}

__forceinline void InterruptTree(AnmId id, short interrupt)
{
    AnmVm *const vm = FindVm(g_AnmManager, id.id);
    if (vm == 0)
        return;
    SendInterrupt(vm, interrupt);
    if (vm->childNode.previous == 0)
        for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next)
            SendInterrupt(node->vm, interrupt);
}

__forceinline void HideTree(AnmId id)
{
    AnmVm *const vm = FindVm(g_AnmManager, id.id);
    if (vm == 0)
        return;
    vm->flags |= 0x20000000u;
    if (vm->childNode.previous == 0)
        for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next)
            node->vm->flags |= 0x20000000u;
}
}

// 0x004203C0: restart the in-game HUD for a new stage.
void RebuildFrameGui()
{
    StageGuiResetView *const gui = reinterpret_cast<StageGuiResetView *>(g_GuiStageState);
    EnableChain(gui->calc);
    EnableChain(gui->draw);
    EnableChain(gui->extra);
    if (gui->meterId.id == 0)
    {
        const AnmId meter = gui->resource->CreateVmByScript(0, 0, 23, 0);
        gui->meterId = meter;
    }

    if ((gui->lifeVms[0].flags & 1) == 0)
    {
        for (unsigned int i = 0; i < 8; ++i)
            gui->resource->BindVmScript(&gui->lifeVms[i], 15 + i);
        for (unsigned int i = 0; i < 8; ++i)
            gui->resource->BindVmScript(&gui->bombVms[i], 23 + i);
        gui->resource->BindVmScript(&gui->frameVm, 81);
    }
    CbdUpdateMeterA(reinterpret_cast<CbdMeterOwner *>(gui),
        *reinterpret_cast<int *>(&g_RibGameState.pad3c[0]),
        *reinterpret_cast<int *>(&g_RibGameState.pad3c[4]));
    CbdUpdateMeterB(reinterpret_cast<CbdMeterOwner *>(gui),
        *reinterpret_cast<int *>(&g_RibGameState.pad3c[8]),
        *reinterpret_cast<int *>(&g_RibGameState.pad3c[12]));

    if (g_FrameNextScene != 8 && (g_RibGameState.flags & 0x20) == 0)
    {
        SpawnGuiVm(gui->rows[0].resource, 0);
        SpawnGuiVm(gui->rows[0].resource, 3);
    }
    if ((g_RibGameState.flags & 0x20) != 0)
        SpawnGuiVm(gui->resource, 79);
    reinterpret_cast<AnmResource *>(
        *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(g_AsciiInf) + 0x1C894))
        ->BindVmScript(&gui->asciiVm, 0);

    if (g_RibFlag4d33cc != 0)
    {
        AnmId banner;
        banner.id = SpawnGuiVm(gui->resource, g_RibGameState.rank + 66);
        gui->bannerId = banner;
        InterruptTree(banner, 3);
    }
    InterruptTree(gui->bannerId, 3);

    for (int row = 0; row < 3; ++row)
        gui->rows[row].current = 0;
    for (int row = 0; row < 3; ++row)
        gui->rows[row].timer = 0;
    const int rank = reinterpret_cast<Ow2Gauge &>(g_RibGameState).GetRank();
    HideTree(gui->rankId);
    PlayerStageResetState *const player = g_PlayerStageReset;
    gui->rankId.id = 0;
    const int script = rank * 3 + 26;
    gui->rankId.id = SpawnGuiVm(player->resource, script);
    ZcGuiUpdateMeterAnms(reinterpret_cast<ZcGui *>(gui));
}
}
