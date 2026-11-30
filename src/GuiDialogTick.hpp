#pragma once

#include "ZunTimer.hpp"

namespace th128 {

// Partial dialogue view: the wrapper advances the timer at +4.
struct GuiDialogScriptState {
    unsigned int unknown000;
    ZunTimer timer;

    int ExecuteScript();
    int Tick();
};

} // namespace th128
