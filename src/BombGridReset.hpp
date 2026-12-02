#pragma once
#include "Rng.hpp"
#include "ZunTimer.hpp"
#include "ZunMath.hpp"
struct BombTrackedObject {
    unsigned int unknown000;
    BombTrackedObject *next;
    unsigned char unknown008[8];
    ZunVec3 position;
    float radius;
    ZunTimer timer;
    unsigned char unknown034[0x4C - 0x34];
    int kind;
};
struct BombTrackedCell { BombTrackedObject *head; unsigned char unknown004[8]; };
struct BombTrackedGrid { unsigned char unknown000[0x65A20]; BombTrackedCell cells[80]; };
struct BombEmission;
struct BombItemEmitter {
    BombEmission *Emit(const ZunVec3 *position, float radius, float angle, int time, int kind, int flags);
};
extern BombTrackedGrid *g_BombTrackedGrid;
extern BombItemEmitter *g_BombItemEmitter;
extern Rng g_BombResetRng;
int ResetBombTrackedObjects();
