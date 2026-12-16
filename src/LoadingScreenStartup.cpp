#include "LoadingScreenStartup.hpp"

namespace th128 {
void LoadingScreenStartupView::Start(const ZunVec3 &position)
{
    if (state == 0) {
        AnmId createdA = resource->CreateVmByScript(0, 0, 23, 0);
        g_LoadingScreenVms[0].id = createdA.id;
        AnmId createdB = resource->CreateVmByScript(1, 0, 23, 0);
        g_LoadingScreenVms[1].id = createdB.id;
        AnmId createdC = resource->CreateVmByScript(2, 0, 23, 0);
        g_LoadingScreenVms[2].id = createdC.id;
        state = 1;

        AnmManager *manager = g_AnmManager;
        AnmVm *a = manager->GetVmById(g_LoadingScreenVms[0]);
        if (a != 0)
            a->position = position;
        AnmVm *b = manager->GetVmById(g_LoadingScreenVms[1]);
        if (b != 0)
            b->position = position;
        AnmVm *c = manager->GetVmById(g_LoadingScreenVms[2]);
        if (c != 0)
            c->position = position;
    }
}

// The target retains a second independently delimited copy.
void LoadingScreenStartupView::StartPeer(const ZunVec3 &position)
{
    if (state == 0) {
        AnmId createdA = resource->CreateVmByScript(0, 0, 23, 0);
        g_LoadingScreenVms[0].id = createdA.id;
        AnmId createdB = resource->CreateVmByScript(1, 0, 23, 0);
        g_LoadingScreenVms[1].id = createdB.id;
        AnmId createdC = resource->CreateVmByScript(2, 0, 23, 0);
        g_LoadingScreenVms[2].id = createdC.id;
        state = 1;

        AnmManager *manager = g_AnmManager;
        AnmVm *a = manager->GetVmById(g_LoadingScreenVms[0]);
        if (a != 0)
            a->position = position;
        AnmVm *b = manager->GetVmById(g_LoadingScreenVms[1]);
        if (b != 0)
            b->position = position;
        AnmVm *c = manager->GetVmById(g_LoadingScreenVms[2]);
        if (c != 0)
            c->position = position;
    }
}
}
