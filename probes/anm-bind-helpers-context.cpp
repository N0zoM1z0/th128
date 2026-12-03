#include "AnmHelpers.hpp"

extern "C" AnmVm *__stdcall AnmBindHelpersProbe(AnmManager *manager, AnmVm *vm, AnmId *id, AnmResource *resource, int script)
{
    AnmHelpers::BindVmScriptByIdPtr(id, script);
    AnmHelpers::BindVmOwnResource(vm, script);
    AnmHelpers::BindVmResource(vm, resource, script);
    AnmHelpers::BindVmResource2(vm, resource, script);
    AnmHelpers::BindVmResourceByIdPtr(id, resource, script);
    return manager->GetVmById(*id);
}
