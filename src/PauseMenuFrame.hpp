#pragma once

#include "PauseResultMenu.hpp"

namespace th128 {
struct PauseMenuFrame : PauseResultMenu {
    int DispatchFrame();         // 0x00436740
    void Open();                 // 0x00436EC0
};
} // namespace th128
