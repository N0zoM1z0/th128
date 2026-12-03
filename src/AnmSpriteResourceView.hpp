#pragma once

#include "ZeroCallMedium8.hpp"

namespace th128 {
// Resource view used by startup's sprite binding, not the indexed sprite-table setter.
struct AnmSpriteResourceView : Zc8AnmLoaded {
    int SetSprite(Zc8AnmVm *vm, int spriteId);
};
}
