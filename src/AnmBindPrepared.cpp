#include "AnmManager.hpp"
#include "AnmResource.hpp"

#include <string.h>

namespace th128 {

// 0x004595F0: bullet and laser callers prepare the VM before binding.
// Unlike BindVmScript, success does not reset the VM or the secondary scales.
void BindPreparedBulletAnimation(AnmResource *resource, int scriptIndex, AnmVm *vm)
{
    if (resource->scriptOffsets[scriptIndex] == 0 || resource->finalizeCursor != 0)
    {
        memset(vm, 0, sizeof(*vm));
        return;
    }

    vm->anmScriptIndex = (short)scriptIndex;
    const short fileId = (short)resource->fileId;
    vm->flags &= ~0xC00U;
    vm->anmFileId = fileId;
    vm->resource = resource;
    vm->stateFlags = (vm->stateFlags & ~0x40U) | 0x80U;
    const unsigned int script = resource->scriptOffsets[scriptIndex];
    vm->scriptDataOffset = script;
    vm->scriptDataOffsetCopy = script;

    vm->timer070.Initialize();
    vm->timer070.currentF = 0.0f;
    vm->timer070.current = 0;
    vm->timer070.previous = -1;
    vm->flags &= ~1U;
    vm->Update();
    ++g_AnmManager->activeVmCount;
    if ((vm->stateFlags & 0xC0U) == 0x80U)
    {
        vm->stateFlags = (vm->stateFlags & ~0x80U) | 0x40U;
    }
}

} // namespace th128
