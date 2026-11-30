#include "GuiDialogTick.hpp"

namespace th128 {

int GuiDialogScriptState::Tick() {
    if (ExecuteScript() != 0)
        return 1;
    timer.Increment();
    return 0;
}

} // namespace th128
