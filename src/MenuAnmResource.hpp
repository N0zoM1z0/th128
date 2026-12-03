#pragma once

#include "AnmManager.hpp"
#include "AnmResource.hpp"

namespace th128 {
struct MenuAnmResource : AnmResource {
    AnmId CreateMenuVm(int scriptIndex);
};
}
