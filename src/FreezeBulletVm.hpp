#pragma once

#include "AnmManager.hpp"

namespace th128 {

// The primary ANM record embedded in a bullet, as seen by the freeze manager.
struct FreezeCloneSource {
    AnmVm original;
    AnmId __stdcall CloneFreezeBulletVm() const;
};
typedef char FreezeCloneSourceSize[(sizeof(FreezeCloneSource) == sizeof(AnmVm)) ? 1 : -1];

}
