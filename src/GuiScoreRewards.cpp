#include "GuiScoreRewards.hpp"
#include "PopupNotifications.hpp"
#include "CleanBatchD.hpp"
#include "SoundManager.hpp"

namespace th128 {

void GuiRewardState::AddLife() {
    ++lives;
    if (lives > 8) {
        lives = 8;
    } else {
        g_SoundManager.PlaySfx(0x12);
        g_PopupNotifications->Show(4, 4, 0);
    }
    CbdUpdateMeterA(reinterpret_cast<CbdMeterOwner *>(g_PopupNotifications),
        g_GuiRewardState.lives, g_GuiRewardState.lifePieces);
}

void GuiRewardState::AddLifePieces(int amount) {
    if (lives >= 9) {
        lifePieces = 0;
        return;
    }
    lifePieces += amount;
    if (lifePieces >= 5) {
        lifePieces = 0;
        AddLife();
    }
    CbdUpdateMeterA(reinterpret_cast<CbdMeterOwner *>(g_PopupNotifications),
        g_GuiRewardState.lives, g_GuiRewardState.lifePieces);
}

} // namespace th128
