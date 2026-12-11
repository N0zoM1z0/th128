#include "EffectBitmapHelpers.hpp"
#include "PauseMenuUpdate.hpp"

extern "C" void __stdcall PauseMenuUpdateContextProbe(th128::PauseMenuUpdate *menu,
    EffMode558 *effect, int action)
{
    menu->Tick();
    effect->SetMode558(action);
}