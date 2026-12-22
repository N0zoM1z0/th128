#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AsciiInf.hpp"
#include "CleanBatchD.hpp"
#include "OpusWave02.hpp"
#include "ReplayInitBatch.hpp"
#include "Supervisor.hpp"
#include "ZeroCallMedium.hpp"

namespace th128 {
namespace {
struct GuiChainFlags
{
    void *vtable;
    unsigned int flags;                          // +0x04
};

// Three of these digit counters restart together at +0x5914 and +0x5954.
struct GuiResetCounter
{
    int value;                                   // +0x00
    unsigned char unknown04[0x50];
};

struct StageGui
{
    unsigned int unknown000[2];
    GuiChainFlags *calc;                         // +0x0008
    GuiChainFlags *draw;                         // +0x000C
    AnmVm lifeVms[8];                            // +0x0010
    AnmVm bombVms[8];                            // +0x2750
    AnmVm frameVm;                               // +0x4E90
    AnmVm asciiVm;                               // +0x5378
    unsigned char unknown5860[0x58C4 - 0x5860];
    AnmId bannerId;                              // +0x58C4
    unsigned char unknown58C8[0x58DC - 0x58C8];
    AnmId meterId;                               // +0x58DC
    unsigned char unknown58E0[0x58F4 - 0x58E0];
    GuiChainFlags *extra;                        // +0x58F4
    unsigned char unknown58F8[0x5904 - 0x58F8];
    AnmResource *frontResource;                  // +0x5904
    unsigned char unknown5908[0x5914 - 0x5908];
    int counter5914;                             // +0x5914
    unsigned char unknown5918[0x5954 - 0x5918];
    int counter5954;                             // +0x5954
    unsigned char unknown5958[0x5968 - 0x5958];
    int counter5968;                             // +0x5968
    unsigned char unknown596C[0x59A8 - 0x596C];
    int counter59A8;                             // +0x59A8
    unsigned char unknown59AC[0x59BC - 0x59AC];
    int counter59BC;                             // +0x59BC
    unsigned char unknown59C0[0x59FC - 0x59C0];
    int counter59FC;                             // +0x59FC
    unsigned char unknown5A00[0x5A30 - 0x5A00];
    AnmId rankId;                                // +0x5A30
    AnmResource *resource;                       // +0x5A34
};
typedef char StageGuiBombs[(offsetof(StageGui, bombVms) == 0x2750) ? 1 : -1];
typedef char StageGuiAsciiVm[(offsetof(StageGui, asciiVm) == 0x5378) ? 1 : -1];
typedef char StageGuiResource[(offsetof(StageGui, resource) == 0x5A34) ? 1 : -1];

struct GuiResetPlayer
{
    unsigned char unknown000[0x10];
    AnmResource *resource;                       // +0x10
};

__forceinline void EnableChain(GuiChainFlags *elem)
{
    if (elem != 0)
        elem->flags |= 2;
}

__forceinline AnmId SpawnGuiVm(AnmResource *resource, int script)
{
    g_Supervisor.EnterCriticalSection(9);
    ++resource->activeVmCount;
    AnmVm *const vm = AllocateAnmVm();
    const ZunVec3 zero = {0.0f, 0.0f, 0.0f};
    vm->stateFlags |= 2u;
    vm->scriptState = 23;
    vm->position = zero;
    resource->BindVmScript(vm, script);
    const AnmId id = vm->RegisterWorldVmAtTail();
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

extern StageGui *g_StageResetGui;                // 0x004B8950
extern GuiResetPlayer *g_GuiResetPlayer;         // 0x004B8A80
extern int g_GuiResetScene;                      // 0x004D33C0

// 0x004203C0: restart the in-game HUD for a new stage.
void ResetStageGui()
{
    StageGui *const gui = g_StageResetGui;
    EnableChain(gui->calc);
    EnableChain(gui->draw);
    EnableChain(gui->extra);
    if (gui->meterId.id == 0)
        gui->meterId = gui->resource->CreateVmByScript(0, 0, 23, 0);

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

    if (g_GuiResetScene != 8 && (g_RibGameState.flags & 0x20) == 0)
    {
        SpawnGuiVm(gui->frontResource, 0);
        SpawnGuiVm(gui->frontResource, 3);
    }
    if ((g_RibGameState.flags & 0x20) != 0)
        SpawnGuiVm(gui->resource, 79);
    reinterpret_cast<AnmResource *>(
        *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(g_AsciiInf) + 0x1C894))
        ->BindVmScript(&gui->asciiVm, 0);

    if (g_RibFlag4d33cc != 0)
    {
        gui->bannerId = SpawnGuiVm(gui->resource, g_RibGameState.rank + 66);
        if (gui->bannerId.id != 0)
        {
            InterruptTree(gui->bannerId, 3);
            InterruptTree(gui->bannerId, 3);
        }
    }

    gui->counter5914 = 0;
    gui->counter5968 = 0;
    gui->counter59BC = 0;
    gui->counter5954 = 0;
    gui->counter59A8 = 0;
    gui->counter59FC = 0;
    const int rank = reinterpret_cast<Ow2Gauge &>(g_RibGameState).GetRank();
    if (gui->rankId.id != 0)
        HideTree(gui->rankId);
    gui->rankId.id = 0;
    gui->rankId = SpawnGuiVm(g_GuiResetPlayer->resource, rank * 3 + 26);
    ZcGuiUpdateMeterAnms(reinterpret_cast<ZcGui *>(gui));
}
}
