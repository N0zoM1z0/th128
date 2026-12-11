#pragma once

#include "PauseMenuUpdate.hpp"

namespace th128 {
struct MenuAnmResource;

struct PauseResultMenu : PauseMenuUpdate {
    MenuAnmResource *menuResource;     // +0x2DC

    void TickGameOver();               // 0x004384E0
};
} // namespace th128
