#include "PlayerStageReset.hpp"
#include "GuiScoreRewards.hpp"
#include "AnmHelpers.hpp"
#include "ZeroCallMedium3.hpp"

namespace th128 {

static inline void SetResetTimer(ZunTimer *timer, int value) {
    timer->Initialize();
    timer->current = value;
    timer->previous = value - 1;
    timer->currentF = (float)value;
}

void ResetFramePlayerState() {
    PlayerStageResetState *player = g_PlayerStageReset;
    player->stateF78 = 1;
    SetResetTimer(&player->timer438FC, -1);
    SetResetTimer(&player->timerF80, 0);
    SetResetTimer(&player->timerF94, 0);
    player->flags &= ~7u;
    player->fieldF70 = 0;
    player->fieldF74 = 0;
    AnmHelpers::DeleteVmByIdPtr(&player->vm87A8);
    player->vm87A8.id = 0;
    AnmHelpers::DeleteVmByIdPtr(&player->vm87AC);
    player->vm87AC.id = 0;
    CbdUpdateMeterA(g_PlayerStageResetGui,
        g_GuiRewardState.lives, g_GuiRewardState.lifePieces);
    Zc3PlayerStartAllOptionAnms(reinterpret_cast<Zc3Player *>(player));
    player->RebuildOptions();
    player->scale87B0 = 1.0f;
    SetResetTimer(&player->timer43910, 0);
}

} // namespace th128
