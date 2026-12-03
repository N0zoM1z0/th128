#include "AnmManager.hpp"

namespace th128 {
void __stdcall BindOwnResourceKeepingState(AnmVm *vm, int script);
void __stdcall BindResourceKeepingState(AnmVm *vm, AnmResource *resource, int script);
void __stdcall BindIdKeepingState(AnmId *id, int script);
}

extern "C" AnmVm *__stdcall AnmBindKeepStateProbe(AnmManager *manager, AnmVm *vm, AnmId *id,
                                                  AnmResource *resource, int script)
{
    th128::BindOwnResourceKeepingState(vm, script);
    th128::BindResourceKeepingState(vm, resource, script);
    th128::BindIdKeepingState(id, script);
    return manager->GetVmById(*id);
}
