#include "AnmManager.hpp"

extern "C" AnmVm *__stdcall AnmInterruptUpdateProbe(AnmManager *manager, AnmId target, AnmId selected, short interrupt)
{
    g_AnmManager->SetInterruptAndUpdate(target, interrupt);
    return manager->GetVmById(selected);
}
