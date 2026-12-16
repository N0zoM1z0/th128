#include "LoadingScreenStartup.hpp"
#include "Supervisor.hpp"

AnmManager *g_AnmManager;
Supervisor g_Supervisor;
namespace th128 {
AnmId g_LoadingScreenVms[3];
}

extern "C" void __stdcall LoadingScreenStartupProbe(th128::LoadingScreenStartupView *screen,
    th128::LoadingScreenStartupView *peer,
    const ZunVec3 *position, AnmResource *resource, int scriptIndex, int initialState, unsigned int flags,
    AnmManager *manager, AnmVm **vm)
{
    screen->Start(*position);
    peer->StartPeer(*position);
    *vm = manager->GetVmById(resource->CreateVmByScript(scriptIndex, position, initialState, flags));
}
