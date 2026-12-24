#include "PauseMenuFrame.hpp"

struct EffMode558;
namespace th128 {
struct TitleFrameView;
int UpdateTitleMode1(TitleFrameView *title);
}

extern "C" void __stdcall PauseResultMenuContextProbe(th128::PauseResultMenu *menu,
    EffMode558 *effect, int action, th128::PauseMenuFrame *opener);

// The title difficulty selection also calls ClampSet, with a live value.
extern "C" void __stdcall PauseResultTitleClampContextProbe(th128::PauseResultMenu *menu,
    EffMode558 *effect, int action, th128::PauseMenuFrame *opener, th128::TitleFrameView *title)
{
    if (title != 0)
        th128::UpdateTitleMode1(title);
    else
        PauseResultMenuContextProbe(menu, effect, action, opener);
}
