#include "MenuAnmResource.hpp"
#include "Supervisor.hpp"

namespace th128 {
AnmId MenuAnmResource::CreateMenuVm(int scriptIndex)
{
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;

    AnmVm *vm = AllocateAnmVm();
    vm->stateFlags |= 2U;
    ZunVec3 position = { 0.0f, 0.0f, 0.0f };
    vm->position = position;
    BindVmScript(vm, scriptIndex);

    AnmId id = { vm->RegisterUiVmAtTail().id };
    vm->stateFlags &= ~0xC0U;
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}
}
