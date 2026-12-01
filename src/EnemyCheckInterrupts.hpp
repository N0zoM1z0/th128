#pragma once

namespace th128 {

struct EciTimer {
    int prev;
    int current;
    float currentF;
    float *gameSpeed;
    unsigned int flags;

    inline void Reset(int val);
};

struct EciInterrupt {
    int hp;         // +0x00
    int time;       // +0x04
    const char *hpSub;   // +0x08
    const char *timeSub; // +0x0C
}; // size 0x10

struct EciEnemy {
    unsigned char pad00[0x1434];
    EciTimer timer;         // +0x1434..+0x1447
    unsigned char pad1448[0x5004 - 0x1448];
    int hp;                 // +0x5004
    int maxHp;              // +0x5008
    int displayHp;          // +0x500C
    int pad5010;
    int interruptHp;        // +0x5014
    unsigned char pad5018[0x50AC - 0x5018];
    unsigned int flags;     // +0x50AC
    unsigned char pad50B0[0x50C4 - 0x50B0];
    EciInterrupt interrupts[8]; // +0x50C4..+0x5143

    const char *CheckInterrupts();
};

struct EciGui {
    unsigned char pad00[0x5A24];
    int bossTimerSec;       // +0x5A24
    int bossTimerFrac;      // +0x5A28
};

struct EciSpellcard {
    unsigned char pad00[0x28];
    int timer;              // +0x28
    unsigned char pad2C[0x7C - 0x2C];
    unsigned int flags;     // +0x7C
    int bonus;              // +0x80
};

struct EciPlayer {
    unsigned char pad00[0x3C];
    int field3C;            // +0x3C
};

struct EciEnemyManager {
    unsigned char pad00[0x18];
    int field18;            // +0x18
};

extern float g_EciGameSpeed;
extern EciGui *g_EciGui;
extern EciSpellcard *g_EciSpellcard;
extern EciPlayer *g_EciPlayer;
extern EciEnemyManager *g_EciEnemyManager;

inline void EciTimer::Reset(int val) {
    if ((flags & 1) == 0) {
        currentF = 0.0f;
        current = 0;
        prev = -999999;
        gameSpeed = &g_EciGameSpeed;
        flags |= 1;
    }
    currentF = (float)val;
    current = val;
    prev = val - 1;
}

} // namespace th128
