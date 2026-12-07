#pragma once

namespace th128 {

struct EspVec3 {
    float x;
    float y;
    float z;
    void UpdatePos();
};

struct EspTimer {
    int prev;
    int current;
    float currentF;
    float *gameSpeed;
    unsigned int flags;

    inline void Reset(int val);
};

struct EspSpawnData {
    EspVec3 pos;            // +0x00..+0x0B
    int field0C;            // +0x0C (param_2[3])
    int field10;            // +0x10 (param_2[4])
    int hp;                 // +0x14 (param_2[5])
    int flag20;             // +0x18 (param_2[6])
    int flag27;             // +0x1C (param_2[7])
    union {
        int extra[12];      // +0x20..+0x4F (raw script parameters)
        struct {
            int integers[4];
            float scalars[4];
            int reserved[4];
        } ex;
    };
    int field50;            // +0x50 (param_2[0x14])
};

struct EspListNode {
    void *entry;            // +0x00
    EspListNode *next;      // +0x04
    EspListNode *prev;      // +0x08
};

struct EspEnemy {
    unsigned char pad00[0x1024];
    unsigned char diffMask; // +0x1024
    unsigned char pad1025[0x11C0 - 0x1025];
    unsigned int field11C0; // +0x11C0
    int field11C4;          // +0x11C4
    EspVec3 field11C8;      // +0x11C8
    unsigned char pad11D4[0x1230 - 0x11D4];
    EspVec3 pos;            // +0x1230..+0x123B
    unsigned char pad123C[0x13EC - 0x123C];
    int field13EC;          // +0x13EC
    int field13F0;          // +0x13F0
    unsigned char pad13F4[0x13FC - 0x13F4];
    int field13FC;          // +0x13FC
    int pad1400;
    int extra[12];          // +0x1404..+0x1433
    unsigned char pad1434[0x145C - 0x1434];
    EspListNode listNode;   // +0x145C..+0x1467
    unsigned char pad1468[0x5000 - 0x1468];
    int field5000;          // +0x5000
    int hp;                 // +0x5004
    int maxHp;              // +0x5008
    unsigned char pad500C[0x501C - 0x500C];
    int field501C;          // +0x501C
    unsigned char pad5020[0x5050 - 0x5020];
    unsigned int field5050; // +0x5050
    int field5054;          // +0x5054
    int field5058;          // +0x5058
    unsigned char pad505C[0x5068 - 0x505C];
    EspTimer timer1;        // +0x5068..+0x507B
    unsigned char pad507C[0x5094 - 0x507C];
    EspTimer timer2;        // +0x5094..+0x50A7
    int field50A8;          // +0x50A8
    unsigned int flags;     // +0x50AC
    unsigned char pad50B0[0x5178 - 0x50B0];

    EspEnemy(const char *subName);
}; // size 0x5178

struct EspEnemyManager {
    unsigned char pad00[0xB8];
    EspListNode *listHead;  // +0xB8
    EspListNode *listTail;  // +0xBC
    int count;              // +0xC0
};

extern EspEnemyManager *g_EspEnemyManager;
extern int g_EspDifficulty;
extern float g_EspGameSpeed;

EspEnemy *__stdcall SpawnEnemy(const char *subName, EspSpawnData *data);

inline void EspTimer::Reset(int val) {
    if ((flags & 1) == 0) {
        currentF = 0.0f;
        current = 0;
        prev = -999999;
        gameSpeed = &g_EspGameSpeed;
        flags |= 1;
    }
    currentF = (float)val;
    current = val;
    prev = val - 1;
}

} // namespace th128
