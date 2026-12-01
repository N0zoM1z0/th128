#pragma once

#include <stddef.h>
#include "AnmManager.hpp"

namespace th128 {
// Partial resource view used by 0x0041F520; original class spelling is unknown.
struct EnemyFrameAnimationResource {
    unsigned char unknown000[0x130];
    int activeVmCount;

    AnmId Create(const ZunVec3 *position, int script, int state);
};
typedef char EnemyFrameAnimationCountOffset[
    (offsetof(EnemyFrameAnimationResource, activeVmCount) == 0x130) ? 1 : -1];
}
