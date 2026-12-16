#include "../src/PlayerUpdate.hpp"
#include "../src/PlayerShotUpdate.hpp"

typedef int (__fastcall *PlayerCallback)(void *);
extern "C" PlayerCallback __stdcall PlayerActiveSystemProbe(AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags, th128::ShotUpdateShot *shot) {
    if (resource != 0)
        resource->CreateVmByScript(script, position, state, flags);
    if (shot != 0)
        th128::UpdateDeceleratingShot(0, shot);
    return &th128::PlayerUpdateCallback;
}
