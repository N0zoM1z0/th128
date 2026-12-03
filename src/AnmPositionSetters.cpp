#include "AnmManager.hpp"

namespace th128 {

void __stdcall SetVmPositionByHandle(AnmId *handle, const ZunVec3 &position)
{
    const AnmId id = { handle->id };
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm != NULL)
    {
        vm->position = position;
    }
}

void __stdcall SetVmZAngleByHandle(AnmId *handle, float z)
{
    const AnmId id = { handle->id };
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm != NULL)
    {
        vm->flags |= 4u;
        vm->unknown02C = z;
    }
}

void __stdcall SetVmGamePositionByHandle(AnmId *handle, const ZunVec3 &position)
{
    const AnmId id = { handle->id };
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm != NULL)
    {
        vm->position.x = (float)(position.x + 128.0 + 192.0);
        vm->position.y = (float)(position.y + 16.0);
        vm->position.z = position.z;
    }
}

void __stdcall SetVmPositionByHandlePeer(AnmId *handle, const ZunVec3 &position)
{
    const AnmId id = { handle->id };
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm != NULL)
    {
        vm->position = position;
    }
}

} // namespace th128
