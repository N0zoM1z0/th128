#pragma once

#include "AnmManager.hpp"
#include "ZunTimer.hpp"
#include "CleanBatchD.hpp"

namespace th128 {

struct PlayerStageResetState {
    unsigned char unknown000[0xF70];
    int fieldF70;
    int fieldF74;
    int stateF78;
    unsigned int unknownF7C;
    ZunTimer timerF80;
    ZunTimer timerF94;
    unsigned char unknownFA8[0x87A8 - 0xFA8];
    AnmId vm87A8;
    AnmId vm87AC;
    float scale87B0;
    unsigned char unknown87B4[0x438EC - 0x87B4];
    unsigned int flags;
    unsigned char unknown438F0[0x0C];
    ZunTimer timer438FC;
    ZunTimer timer43910;

    void RebuildOptions();
};

extern PlayerStageResetState *g_PlayerStageReset;
extern CbdMeterOwner *g_PlayerStageResetGui;
void ResetFramePlayerState();

} // namespace th128
