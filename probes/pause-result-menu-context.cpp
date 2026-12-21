#include "EffectBitmapHelpers.hpp"
#include "PauseMenuFrame.hpp"

extern "C" void __stdcall PauseResultMenuContextProbe(th128::PauseResultMenu *menu,
    EffMode558 *effect, int action, th128::PauseMenuFrame *opener)
{
    if (opener != 0)
        opener->Open();
    if (menu->state >= 0xD && menu->state <= 0x15)
        menu->TickGameOver();
    else if (menu->state >= 0x16 && menu->state <= 0x1C)
        menu->TickStageClear();
    else if (menu->state > 0 && menu->state < 0xD)
        menu->Tick();
    effect->SetMode558(action);
}
