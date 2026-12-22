// Forwarding copies that nothing in the game calls.
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "SceneFlash.hpp"

#include <new>

namespace th128 {
namespace {
// Motion block copied into a VM's owned extra data.
struct VmMotionExtra
{
    ZunVec3 position;
    ZunVec3 velocity;
    float value18, value1C, value20, value24, value28, value2C;
    int mode;
};
typedef char VmMotionExtraSize[(sizeof(VmMotionExtra) == 0x34) ? 1 : -1];
}

// 0x00404AD0: report a failed stage load as -1.
int __stdcall LoadStdStatus(SceneFlashOwner *owner, const char *filename)
{
    return owner->LoadStd(filename) != 0 ? -1 : 0;
}

// 0x00407E90
AnmId __stdcall SpawnScriptAtOrigin(AnmResource *resource, int script, int state)
{
    return resource->CreateVmByScript(script, 0, state, 0);
}

// 0x00414280
AnmId __stdcall SpawnScriptAt(AnmResource *resource, const ZunVec3 *position, int script,
    int state)
{
    return resource->CreateVmByScript(script, position, state, 0);
}

// 0x00412E20 and 0x004147C0: two identical out-of-line id stores.
void __stdcall StoreAnmId(AnmId *out, unsigned int value)
{
    out->id = value;
}

// 0x004123A0: give a VM its own copy of a motion block and start it there.
int __stdcall AttachMotionExtra(AnmVm *vm, const void *source)
{
    const VmMotionExtra &from = *reinterpret_cast<const VmMotionExtra *>(source);
    VmMotionExtra *const extra = new VmMotionExtra;
    vm->extraData = extra;
    extra->position = from.position;
    extra->velocity = from.velocity;
    extra->value18 = from.value18;
    extra->value1C = from.value1C;
    extra->value20 = from.value20;
    extra->value24 = from.value24;
    extra->value28 = from.value28;
    extra->value2C = from.value2C;
    extra->mode = from.mode;
    vm->position = extra->position;
    return 0;
}
}
