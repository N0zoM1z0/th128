#include "../src/PlayerUpdate.hpp"
#include "../src/PopupNotifications.hpp"
#include "../src/SoundManager.hpp"
typedef void (__stdcall *PlayerBombGaugeFunction)(int);
extern "C" void __stdcall PlayerBombGaugeProbe(PopupNotifications *popup, int kind, int value, PlayerBombGaugeFunction *function)
{
    *function = &th128::AdjustPlayerBombGauge;
    g_SoundManager.PlaySfx(kind);
    popup->Show(kind, kind, value);
}
