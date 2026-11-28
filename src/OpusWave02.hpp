#pragma once

#include <time.h>

namespace th128 {

#pragma pack(push, 4)

// ---- 0x004415A0: stamp the replay header at stage end ----
struct Ow2ReplayStage {
    unsigned char pad00[0x0C];
    __time64_t date;      // +0x0C
    int score;            // +0x14
    unsigned char pad18[0x54 - 0x18];
    float slowRate;       // +0x54
    unsigned char pad58[0x5C - 0x58];
    int stageValue;       // +0x5C
    unsigned char pad60[0x68 - 0x60];
    int resultValue;      // +0x68
};
struct Ow2ReplayManager {
    unsigned char pad00[0x1C];
    Ow2ReplayStage *stage; // +0x1C
};
struct Ow2FrameStats {
    unsigned char pad00[0x24];
    double slowFrames;    // +0x24
    double totalFrames;   // +0x2C

    float GetSlowRatio() { return (float)(slowFrames / totalFrames); }
};
extern Ow2ReplayManager *g_Ow2ReplayManager; // 0x004B8A84
extern Ow2FrameStats *g_Ow2FrameStats;       // 0x004B894C
struct Ow2GameGlobals {
    int hiScore;          // 0x004B4CC0
    int score;            // 0x004B4CC4
    unsigned char pad08[0x54 - 0x08];
    int resultValue;      // 0x004B4D14
};
extern Ow2GameGlobals g_Ow2Game; // 0x004B4CC0

#pragma pack(pop)

int __stdcall Ow2StampReplayStage(int cleared);

// ---- 0x0041F370: axis-aligned rectangle overlap (centre/size) ----
int __stdcall Ow2RectsOverlap(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2);

// ---- 0x004271C0: rank index of a gauge value against a 15-step table ----
extern int g_Ow2RankMode;                 // 0x004B4D0C
extern const int g_Ow2RankThresholds[2][15]; // 0x004A28C0
struct Ow2Gauge {
    unsigned char pad00[0xA0];
    float value; // +0xA0

    int GetRank();
};

// ---- 0x0041E9B0: cancel live bullets near an enemy ----
struct Ow2Bullet {
    unsigned int flags;           // +0x0000
    unsigned char pad0004[0x9D8 - 4];
    float posX;                   // +0x09D8
    float posY;                   // +0x09DC
    unsigned char pad09E0[0xA2A - 0x9E0];
    short state;                  // +0x0A2A
    unsigned char pad0A2C[0x11B0 - 0xA2C];
    short type;                   // +0x11B0
    unsigned char pad11B2[0x11B8 - 0x11B2];
};
struct Ow2BulletManager {
    unsigned char pad00[0x64];
    Ow2Bullet bullets[2000];      // +0x64
};
extern Ow2BulletManager *g_Ow2BulletManager; // 0x004B8930
void Ow2CancelBullet(Ow2Bullet *bullet);
struct Ow2Enemy {
    unsigned char pad000[0x34];
    float posX;   // +0x34
    float posY;   // +0x38
    unsigned char pad03C[0x24C - 0x3C];
    float accum;  // +0x24C
    float step;   // +0x250

    int CancelNearbyBullets();
};

} // namespace th128
