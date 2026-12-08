#include "ItemVmReset.hpp"

#include <stddef.h>

namespace th128 {
typedef char ItemVmEntryState[(offsetof(ItemVmEntry, state) == 0xA18) ? 1 : -1];
typedef char ItemVmEntrySize[(sizeof(ItemVmEntry) == 0xA40) ? 1 : -1];

// 0x00429720: reset the entry's VM for reuse and bind the item type's script
// (0xE8 + type) from the bullet animation file.
int ItemVmEntry::RebindVm()
{
    int script = type + 0xE8;
    ItemVmBulletPool *bullets = g_ItemVmBulletPool;
    state = 2;
    AnmResource *resource = bullets->resource;
    Vm()->ResetForReuse();
    vmFontWidth = 0x10;
    vmFontHeight = 0x10;
    resource->BindVmScript(Vm(), script);
    return 0;
}

void RebindFontVm(AnmResource *resource, FontVmView *vm, int script)
{
    vm->Vm()->ResetForReuse();
    vm->fontWidth = 0x10;
    vm->fontHeight = 0x10;
    resource->BindVmScript(vm->Vm(), script);
}

void __stdcall BindFontVmRange(FontVmView *vms, int firstScript, AnmResource *resource, int count)
{
    for (; count != 0; --count) {
        AnmVm *vm = vms->Vm();
        vm->ResetForReuse();
        vms->fontHeight = 0x10;
        vms->fontWidth = 0x10;
        resource->BindVmScript(vm, firstScript);
        *reinterpret_cast<short *>(vm->unknown41C) = vm->anmFileIndex;
        ++firstScript;
        ++vms;
    }
}
}
