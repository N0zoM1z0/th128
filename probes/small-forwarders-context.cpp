// None of these has a caller in the game; keep each argument live here.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/SceneFlash.hpp"

namespace th128 {
int __stdcall LoadStdStatus(SceneFlashOwner *owner, const char *filename);
AnmId __stdcall SpawnScriptAtOrigin(AnmResource *resource, int script, int state);
AnmId __stdcall SpawnScriptAt(AnmResource *resource, const ZunVec3 *position, int script,
    int state);
void __stdcall StoreAnmId(AnmId *out, unsigned int value);
int __stdcall AttachMotionExtra(AnmVm *vm, const void *source);
}

extern "C" unsigned int __stdcall SmallForwardersProbe(th128::SceneFlashOwner *owner,
    const char *name, AnmResource *resource, const ZunVec3 *position, int script, int state,
    AnmVm *vm, const void *source)
{
    using namespace th128;
    AnmId id;
    StoreAnmId(&id, LoadStdStatus(owner, name));
    const AnmId first = SpawnScriptAtOrigin(resource, script, state);
    const AnmId second = SpawnScriptAt(resource, position, script, state);
    return id.id + first.id + second.id + AttachMotionExtra(vm, source);
}
