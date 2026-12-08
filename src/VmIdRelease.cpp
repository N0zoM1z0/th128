#include "VmIdRelease.hpp"

namespace th128 {
void VmIdOwner68::DeleteVm()
{
    AnmHelpers::DeleteVmByIdPtr(&vm);
}

// 0x00414E80: mark the freeze owner finished (bit 5) and delete its VM.
void EndFreezeVm()
{
    FreezeVmOwner *owner = g_FreezeVmOwner;
    owner->flags |= 0x20;
    AnmHelpers::DeleteVmByIdPtr(&owner->vm);
}
}
