#include "AnmManager.hpp"

namespace th128 {
int UpdateWorldAnimationLists(AnmManager *manager);
}

extern "C" int __stdcall AnmWorldUpdateProbe(AnmManager *manager, AnmVm *vm)
{
    th128::UpdateWorldAnimationLists(manager);
    return manager->CleanupVm(vm);
}
