#pragma once

#include "PauseMenuUpdate.hpp"

namespace th128 {
struct MenuAnmResource;

struct PauseResultMenu : PauseMenuUpdate {
    MenuAnmResource *menuResource;     // +0x2DC

    void TickGameOver();               // 0x004384E0
    void TickStageClear();             // 0x00439270
};
} // namespace th128
