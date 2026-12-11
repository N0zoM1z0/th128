#include "EffectBitmapHelpers.hpp"
#include "PauseMenuUpdate.hpp"

// Pause supplies finishStage=1; the other replay-save callers supply 0.
extern "C" int __stdcall PauseMenuUpdateContextProbe(th128::PauseMenuUpdate *menu,
    EffMode558 *effect, int action, const th128::ReplayPlayerName *name,
    const char *path, int finishStage)
{
    menu->Tick();
    effect->SetMode558(action);
    return name->SaveReplay(path, finishStage);
}