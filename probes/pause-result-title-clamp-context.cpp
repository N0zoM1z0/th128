#include "GameWindowState.hpp"
#include "PauseMenuFrame.hpp"

struct EffMode558;
namespace th128 {
struct TitleFrameView;
int UpdateTitleMode1(TitleFrameView *title);
}

extern "C" void __stdcall PauseResultMenuContextProbe(th128::PauseResultMenu *menu,
    EffMode558 *effect, int action, th128::PauseMenuFrame *opener);

// Two facts about the whole program that the menus depend on:
// - The title difficulty selection also calls ClampSet, with a live value.
// - The window object's address escapes. The original's 0x004545D0 passes its
//   members to SystemParametersInfoA in the same way.
extern "C" void __stdcall PauseResultTitleClampContextProbe(th128::PauseResultMenu *menu,
    EffMode558 *effect, int action, th128::PauseMenuFrame *opener, th128::TitleFrameView *title)
{
    if (title != 0) {
        SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_GameWindow.savedScreenSave, 0);
        th128::UpdateTitleMode1(title);
    } else {
        PauseResultMenuContextProbe(menu, effect, action, opener);
    }
}
