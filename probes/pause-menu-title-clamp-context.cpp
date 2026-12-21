#include "PauseMenuUpdate.hpp"

struct EffMode558;
namespace th128 {
struct TitleFrameView;
int UpdateTitleMode1(TitleFrameView *title);
}

extern "C" int __stdcall PauseMenuUpdateContextProbe(th128::PauseMenuUpdate *menu,
    EffMode558 *effect, int action, const th128::ReplayPlayerName *name,
    const char *path, int finishStage);

// The title difficulty selection also calls ClampSet, with a live value.
extern "C" int __stdcall PauseMenuTitleClampContextProbe(th128::PauseMenuUpdate *menu,
    EffMode558 *effect, int action, const th128::ReplayPlayerName *name,
    const char *path, int finishStage, th128::TitleFrameView *title)
{
    if (title != 0)
        return th128::UpdateTitleMode1(title);
    return PauseMenuUpdateContextProbe(menu, effect, action, name, path, finishStage);
}
