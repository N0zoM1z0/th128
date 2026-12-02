#pragma once

#include "AnmVm.hpp"

struct BombState
{
    unsigned int flags;
    unsigned char unknown004[0x14 - 4];
    ZunTimer timer14;
    ZunTimer timer28;
    unsigned char unknown03C[0x4C - 0x3C];
    AnmVm vm;
    unsigned char unknown534[0x558 - 0x534];

    BombState();
};

typedef char BombStateSize[(sizeof(BombState) == 0x558) ? 1 : -1];
typedef char BombStateVmOffset[(offsetof(BombState, vm) == 0x4C) ? 1 : -1];
extern BombState *g_BombState;
