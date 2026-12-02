#pragma once
#include "Rng.hpp"
#include "ZunTimer.hpp"
#include "ZunMath.hpp"
// The grid sentinel view below starts at each sentinel's next field.
struct BombTrackedObject;
struct BombTrackedNode {
    BombTrackedObject *owner;
    BombTrackedNode *next, *previous;
};
struct BombTrackedObject : BombTrackedNode {
    int active;
    ZunVec3 position;
    float radius;
    ZunTimer timer;
    ZunTimer phaseTimer;
    int state;
    int kind;
};
struct BombTrackedCell { BombTrackedNode *head; unsigned char unknown004[8]; };
struct BombTrackedGrid { unsigned char unknown000[0x65A20]; BombTrackedCell cells[80]; };
struct BombEmissionMotion {
    ZunVec3 position;
    unsigned char unknown00C[0x34 - 0x0C];
};
struct BombEmission {
    float radius, angle;
    unsigned char unknown008[0x18 - 8];
    BombEmissionMotion motion;
    ZunTimer timer;
    int kind, counter, limit, mode, parameter;
    unsigned int flags;
};
struct BombItemEmitter {
    unsigned char unknown000[0x8EDC];
    BombEmission emissions[2000];
    unsigned char unknown4385C[0x43A8C - 0x4385C];
    int cursor;
    BombEmission *Emit(const ZunVec3 *position, float radius, float angle, int time, int kind, int flags);
};
extern BombTrackedGrid *g_BombTrackedGrid;
extern BombItemEmitter *g_BombItemEmitter;
extern Rng g_BombResetRng;
int ResetBombTrackedObjects();
