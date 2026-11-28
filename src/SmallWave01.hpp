#pragma once
#include <string.h>

namespace th128 {

// 1. 0x00415270 (97B)
struct Sw1Node {
    void *entry;
    Sw1Node *next;
    Sw1Node *prev;
};
struct Sw1Enemy {
    unsigned char pad00[0x145C];
    Sw1Node node; // +0x145C
};
struct Sw1EnemyMgr {
    unsigned char pad00[0xB8];
    Sw1Node *head; // +0xB8
    Sw1Node *tail; // +0xBC
    int count;     // +0xC0
};
extern Sw1EnemyMgr *g_Sw1EnemyMgr;
void Sw1UnlinkEnemy(Sw1Enemy *e);

// 2. 0x004518E0 (66B)
extern int g_Sw1ImgSize;
extern unsigned short *g_Sw1ImgPixels;
void Sw1Fill4444(unsigned int rgb);

// 3. 0x00468190 (57B)
struct Sw1ChainSlot {
    int f00;
    unsigned int flags; // +0x04
    int f08;
    int f0C;
    int f10;
    Sw1ChainSlot *self; // +0x14
    int f18;
    int f1C;
    int pad20;          // +0x20 (total 0x24)

    inline void Init() {
        flags &= ~1U;
        f08 = 0;
        f0C = 0;
        f10 = 0;
        f00 = 0;
        self = this;
        f18 = 0;
        f1C = 0;
    }
};
struct Sw1ChainPair {
    Sw1ChainSlot a; // +0x00..+0x23
    Sw1ChainSlot b; // +0x24..+0x47
    int pad48;
    int f4C;        // +0x4C
};
void Sw1InitChainPair(Sw1ChainPair *p);

// 4. 0x0045DFD0 (54B)
struct Sw1AnmResRef {
    int slot;
};
struct Sw1AnmEntry {
    unsigned char pad00[0x120];
    int valid; // +0x120
};
struct Sw1AnmListNode;
struct Sw1AnmVm {
    unsigned char pad00[0x10];
    Sw1AnmListNode *children; // +0x10
    unsigned char pad14[0x41E - 0x14];
    short childId;            // +0x41E
    unsigned char pad420[0x428 - 0x420];
    Sw1AnmResRef *resPtr;     // +0x428
    unsigned char pad42C[0x4B0 - 0x42C];
    unsigned int flags4B0;    // +0x4B0
};
struct Sw1AnmListNode {
    Sw1AnmVm *vm;
    Sw1AnmListNode *next;
};
struct Sw1AnmMgr {
    unsigned char pad00[0x4E90C0];
    Sw1AnmEntry *entries[8]; // +0x4E90C0
};
extern Sw1AnmMgr *g_Sw1AnmMgr;
int Sw1IsAnmVmValid(Sw1AnmVm *vm);

// 5. 0x00414E10 (49B)
struct Sw1Gui {
    unsigned char pad00[0x5A24];
    int bossSec;  // +0x5A24
    int bossFrac; // +0x5A28
};
extern Sw1Gui *g_Sw1Gui;
void __fastcall Sw1SetBossTimer(int sec, int unused, int frac);

// 6. 0x0043E370 (49B)
struct Sw1Vec2i {
    int x;
    int y;
};
Sw1Vec2i *Sw1Div100Vec2(Sw1Vec2i *out, const Sw1Vec2i *in);

// 7. 0x004425C0 (46B)
struct Sw1ReplayHeader {
    unsigned int magic;   // +0x00
    union {
        unsigned int verAll;
        unsigned short ver;
    };                    // +0x04
    int f08;              // +0x08
    int f0C;              // +0x0C
    int f10;              // +0x10
    int f14;              // +0x14
    int f18;              // +0x18
    int f1C;              // +0x1C
    int f20;              // +0x20
};
void Sw1InitReplayHeader(Sw1ReplayHeader *h);

// 8 & 9. 0x00444FA0 (99B) & 0x00445010 (99B)
struct Sw1UiObj {
    unsigned char pad00[0x610];
    int vmId; // +0x610
};
struct Sw1UiObj2 {
    unsigned char pad00[0x2C8];
    int vmIds[16]; // +0x2C8
};
Sw1AnmVm *__stdcall Sw1FindAnmVm(Sw1AnmMgr *mgr, int id);
void Sw1SelectChildSetBit2(Sw1UiObj *obj, int childId);
void Sw1SelectChildClrBit2(Sw1UiObj2 *obj, int idx, int childId);

// 10. 0x0046AB00 (98B)
const char *Sw1CopySjisLine(const char *src, char *dst, int maxLen);

// 11 & 12. 0x004564F0 (79B) & 0x00456620 (79B)
struct Sw1SupFlags {
    unsigned int b0 : 10;
    unsigned int bit10 : 1;
    unsigned int bit11 : 1;
    unsigned int rest : 20;
};
struct Sw1SupCfg {
    unsigned char pad00[0x20];
    int flag20; // +0x20 (0x4d2e88)
    int flag24; // +0x24 (0x4d2e8c)
};
extern Sw1SupCfg g_Sw1SupCfg;
extern Sw1SupFlags g_Sw1SupFlags;
void Sw1ReadSupCfg(Sw1SupCfg *cfg);
void Sw1SyncSupFlagsA();
void Sw1SyncSupFlagsB();

// 13. 0x004425F0 (63B)
struct Sw1ItemObj {
    unsigned char pad00[0x1518];
    void *self1518;   // +0x1518
    int field151C;    // +0x151C
    unsigned char pad1520[0x18A0 - 0x1520];
    int *ptr18A0;     // +0x18A0
    Sw1Node node;     // +0x18A4..+0x18AF (0x18B0)

    Sw1ItemObj();
};

// 14 & 15. 0x0041E0D0 (61B) & 0x00414380 (55B)
struct Sw1EclHost {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void *GetGlobalVarPtr(int id) = 0; // +0x08
};
struct Sw1EclIns {
    unsigned char pad00[8];
    unsigned char flags; // +0x08
    unsigned char pad09[7];
    int arg0;            // +0x10
};
struct Sw1EclStack {
    unsigned char data[0x1004];
    int base;

    inline void *GetPtr(int offset) {
        int idx = base + offset;
        return data + idx;
    }
};
struct Sw1EclCtx {
    int pad00;
    Sw1EclIns *ins;       // +0x04
    Sw1EclStack stack;    // +0x08..+0x100F
    int pad1010;
    Sw1EclHost *host;     // +0x1014
};
struct Sw1EclVm {
    int pad00;
    Sw1EclCtx *ctx; // +0x04
};
struct Sw1EnemyData {
    unsigned char pad00[0x3F7C];
    Sw1EclVm *vm; // +0x3F7C
};
void *Sw1GetEclIntPtrFromEnemy(Sw1EnemyData *d);
void *Sw1GetEclIntPtr(Sw1EclVm *vm);

// 16. 0x00415A20 (57B)
struct Sw1GameState {
    unsigned char pad00[0x60];
    unsigned int flags60; // +0x60
};
extern Sw1GameState *g_Sw1GameState;
int Sw1EnemyTickImpl(Sw1Enemy *e);
int Sw1EnemyTickGate(Sw1Enemy *e);

} // namespace th128
