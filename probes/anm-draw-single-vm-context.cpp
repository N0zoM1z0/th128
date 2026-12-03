#include "AnmHelpers.hpp"
#include "AnmManager.hpp"

typedef void (__stdcall *VmDrawRoutine)(AnmVm *);

extern "C" VmDrawRoutine __stdcall DrawSingleVmProbe(AnmVm *vm, AnmManager *manager)
{
    vm->Draw(manager);
    return AnmHelpers::DrawSingleVm;
}
