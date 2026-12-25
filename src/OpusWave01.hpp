#pragma once

namespace th128 {

// ---- 0x00415270: unlink an enemy from the manager's active list ----
struct Ow1ListNode {
    void *entry;
    Ow1ListNode *next;
    Ow1ListNode *prev;
};
struct Ow1Enemy {
    unsigned char pad0000[0x145C];
    Ow1ListNode node; // +0x145C
};
struct Ow1EnemyManager {
    unsigned char pad00[0xB8];
    Ow1ListNode *head; // +0xB8
    Ow1ListNode *tail; // +0xBC
    int count;         // +0xC0
};
extern Ow1EnemyManager *g_Ow1EnemyManager; // 0x004B8948

void Ow1UnlinkEnemy(Ow1Enemy *enemy);

// ---- 0x00412700: copy vertex pairs into per-VM quad storage ----
struct Ow1Vertex28 {
    int v[7];
};
struct Ow1VertexPair {
    Ow1Vertex28 a;
    Ow1Vertex28 b;
};
struct Ow1Vm {
    unsigned char pad000[0x4AC];
    Ow1Vertex28 *verts; // +0x4AC, two vertices per strip column
};
struct Ow1Strip {
    int vmCount;        // +0x00
    int vertexCount;    // +0x04
    int unknown08;
    Ow1Vm **vms;        // +0x0C
    Ow1Vertex28 *verts; // +0x10
};

void Ow1CopyStripPairs(Ow1Strip *strip);

// ---- shared ZunTimer-shaped counter ----
extern float g_Ow1GameSpeed; // 0x004B6F58
struct Ow1Timer {
    int prev;
    int current;
    float currentF;
    float *gameSpeed;
    unsigned int flags;

    inline void Reset(int val) {
        if ((flags & 1) == 0) {
            currentF = 0.0f;
            current = 0;
            prev = -999999;
            gameSpeed = &g_Ow1GameSpeed;
            flags |= 1;
        }
        currentF = (float)val;
        current = val;
        prev = val - 1;
    }
};

// ---- 0x00444D20: select a new mode, remembering the previous one ----
struct Ow1ModeOwner {
    unsigned char pad000[0x1C];
    int mode;      // +0x1C
    int prevMode;  // +0x20
    int modeStep;  // +0x24
    unsigned char pad028[0x2B4 - 0x28];
    Ow1Timer modeTimer; // +0x2B4
};
inline void __stdcall Ow1SetMode(Ow1ModeOwner *owner, int mode) {
    int old = owner->mode;
    owner->mode = mode;
    owner->prevMode = old;
    owner->modeStep = 0;
    owner->modeTimer.Reset(0);
}

} // namespace th128
