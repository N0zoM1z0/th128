#pragma once

#include "AnmManager.hpp"

struct ChainElem;

struct BombState
{
    unsigned int flags;
    unsigned char unknown004[0x14 - 4];
    ZunTimer timer14;
    ZunTimer timer28;
    int active;
    AnmId effectId, unknownId, worldId;
    AnmVm vm;
    void *allocation534;
    void *background538;
    ZunVec3 position;
    float radius, duration;
    int cardActive;
    ChainElem *extraChain;

    BombState();
};

typedef char BombStateSize[(sizeof(BombState) == 0x558) ? 1 : -1];
typedef char BombStateVmOffset[(offsetof(BombState, vm) == 0x4C) ? 1 : -1];
extern BombState *g_BombState;

int __fastcall TickBombState(void *context);
