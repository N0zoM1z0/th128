#include "AnmManager.hpp"
#include "AnmResource.hpp"

#include <string.h>

namespace th128 {

void __stdcall BindVmScriptKeepState(AnmVm *vm, AnmResource *resource, int scriptIndex)
{
    const unsigned int script = resource->scriptOffsets[scriptIndex];
    if (script == 0 || resource->finalizeCursor != 0)
        return;

    vm->anmScriptIndex = (short)scriptIndex;
    vm->resource = resource;
    if (vm->flags & 0x400U)
    {
        vm->flags |= 8U;
        vm->flags ^= 0x400U;
        // Naming the binary64 intermediate recovers this owner's aligned frame.
        const double reflected = vm->scaleX * -1.0;
        vm->scaleX = (float)reflected;
    }

    const unsigned short defaultFlags = 7;
    memcpy(&vm->flags, &defaultFlags, sizeof(defaultFlags));
    vm->color = 0xFFFFFFFFU;
    vm->timer070.currentF = 0.0f;
    vm->timer070.current = 0;
    vm->timer070.previous = -999999;
    vm->viewMode = 0;
    vm->colorTransition.duration = 0;
    vm->effectTransition.duration = 0;
    vm->positionTransition.duration = 0;
    vm->scaleTransition.duration = 0;
    vm->secondaryScaleTransition.duration = 0;
    vm->secondaryColorTransition.duration = 0;
    vm->secondaryEffectTransition.duration = 0;

    // The binder reads the low word directly from the resource's file ID.
    memcpy(&vm->anmFileId, &resource->fileId, sizeof(vm->anmFileId));
    vm->flags &= ~0xC00U;
    vm->resource = resource;
    vm->scriptDataOffset = script;
    vm->scriptDataOffsetCopy = script;
    vm->timer070.Initialize();
    vm->timer070.currentF = 0.0f;
    vm->timer070.current = 0;
    vm->timer070.previous = -1;
    vm->flags &= ~1U;
    vm->Update();
    ++g_AnmManager->activeVmCount;
}

void __stdcall BindOwnResourceKeepingState(AnmVm *vm, int script)
{
    if (vm->resource != NULL)
        BindVmScriptKeepState(vm, vm->resource, script);
}

void __stdcall BindResourceKeepingState(AnmVm *vm, AnmResource *resource, int script)
{
    BindVmScriptKeepState(vm, resource, script);
}

void __stdcall BindIdKeepingState(AnmId *id, int script)
{
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm != NULL)
        BindVmScriptKeepState(vm, vm->resource, script);
}

} // namespace th128
