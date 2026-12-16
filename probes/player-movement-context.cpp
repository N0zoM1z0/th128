#include "../src/PlayerUpdate.hpp"

extern "C" int __stdcall PlayerMovementProbe(th128::PlayerUpdateState *player,
    AnmResource *resource, const ZunVec3 *position, int script, int state, unsigned int flags) {
    if (resource != 0)
        resource->CreateVmByScript(script, position, state, flags);
    return th128::PlayerUpdateCallback(player);
}
