#pragma once

#include "AnmManager.hpp"
#include "ZunTimer.hpp"
#include "CleanBatchD.hpp"
#include "PlayerOptions.hpp"

struct ChainElem;

namespace th128 {

struct PlayerStageResetState {
    unsigned int ownerFlags;
    unsigned int unknown004;
    ChainElem *calcElement;
    ChainElem *drawElement;
    PlayerOptionResource *resource;
    unsigned char unknown014[0xED8 - 0x14];
    PlayerOptionFixedPosition position;
    unsigned char unknownEE0[0xF70 - 0xEE0];
    int fieldF70;
    int fieldF74;
    int stateF78;
    PlayerOptionPositionData *optionPositionData;
    ZunTimer timerF80;
    ZunTimer timerF94;
    unsigned char unknownFA8[0x87A8 - 0xFA8];
    AnmId vm87A8;
    AnmId vm87AC;
    float scale87B0;
    PlayerOption options[8];
    unsigned char unknown8ED4[0x438EC - 0x8ED4];
    unsigned int flags;
    unsigned int unknown438F0[2];
    int previousOptionCount;
    ZunTimer timer438FC;
    ZunTimer timer43910;
    unsigned char unknown43924[0x4397C - 0x43924];
    float optionAngle;
    unsigned char unknown43980[0x43A88 - 0x43980];
    int focused;

    void RebuildOptions();
};

typedef char PlayerOptionsOffset[(offsetof(PlayerStageResetState, options) == 0x87B4) ? 1 : -1];
typedef char PlayerOptionCountOffset[(offsetof(PlayerStageResetState, previousOptionCount) == 0x438F8) ? 1 : -1];
typedef char PlayerFocusedOffset[(offsetof(PlayerStageResetState, focused) == 0x43A88) ? 1 : -1];

extern PlayerStageResetState *g_PlayerStageReset;
extern CbdMeterOwner *g_PlayerStageResetGui;
void ResetFramePlayerState();

} // namespace th128
