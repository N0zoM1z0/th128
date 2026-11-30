#include "../src/GuiDialogTick.hpp"

extern "C" int __stdcall GuiDialogTickProbe(
    th128::GuiDialogScriptState *dialog, ZunTimer *timer) {
    int result = dialog->Tick();
    timer->Increment();
    return result;
}
