#include "LoadingScreenCancel.hpp"

AnmManager *g_AnmManager;
namespace th128 {
AnmId g_LoadingScreenVms[3];
int g_LoadingScreenVisible;
}

extern "C" void __stdcall LoadingScreenCancelProbe(th128::LoadingScreenCancelView *view,
    unsigned int id, int interrupt)
{
    view->Cancel();
    AnmId vm = { id };
    g_AnmManager->StopVmById(vm, (short)interrupt);
}
