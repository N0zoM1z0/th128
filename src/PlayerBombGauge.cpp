#include "PlayerUpdate.hpp"
#include "PopupNotifications.hpp"
#include "SoundManager.hpp"
#include "ZeroCallMedium.hpp"

namespace th128 {
void __stdcall AdjustPlayerBombGauge(int amount)
{
    int previous = g_PlayerUpdateGame.fB0;
    int current = previous + amount;
    g_PlayerUpdateGame.fB0 = current;
    if (current > 30000) {
        current = 30000;
        g_PlayerUpdateGame.fB0 = 30000;
    }
    if (current / 10000 > previous / 10000) {
        g_SoundManager.PlaySfx(72);
        g_PopupNotifications->Show(2, 0);
        ZcGuiUpdateMeterAnms(reinterpret_cast<ZcGui *>(g_PopupNotifications));
        return;
    }
    if (current < 0) g_PlayerUpdateGame.fB0 = 0;
}
}
