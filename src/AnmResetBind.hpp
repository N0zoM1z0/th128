#pragma once

#include "AnmVm.hpp"
#include "AnmSpriteResourceView.hpp"

namespace th128 {
struct AnmSpriteVm : AnmVm {
    int ResetAndBind(AnmResource *anm, int spriteId);
};
}
