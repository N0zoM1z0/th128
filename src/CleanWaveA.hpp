#pragma once

namespace th128 {

struct CwaTimer {
    int prev;
    int current;
    float currentF;
    float *gameSpeed;
    unsigned int flags;

    inline void Reset(int val);
};

extern float g_CwaGameSpeed;

inline void CwaTimer::Reset(int val) {
    if ((flags & 1) == 0) {
        currentF = 0.0f;
        current = 0;
        prev = -999999;
        gameSpeed = &g_CwaGameSpeed;
        flags |= 1;
    }
    currentF = (float)val;
    current = val;
    prev = val - 1;
}

// 1. 0x00420020 (165B)
struct CwaGameGlobals {
    unsigned char pad00[0xA8];
    int encodedFreeze; // +0xA8
};
extern CwaGameGlobals *g_CwaGameGlobals;
void __stdcall CwaDecodeFreeze(int *outWhole, int *outFrac);

// 2. 0x00412700 (131B)
struct CwaVertex28 {
    unsigned int d[7]; // 0x1C bytes
};
struct CwaStripVm {
    unsigned char pad00[0x4AC];
    CwaVertex28 *vertices; // +0x4AC
};
struct CwaStripMesh {
    int rowCount;          // +0x00
    int colCount;          // +0x04
    int pad08;             // +0x08
    CwaStripVm **vms;      // +0x0C
    CwaVertex28 *vertices; // +0x10
};
void CwaUpdateStripVertices(CwaStripMesh *mesh);

// 3. 0x00444010 (210B)
struct CwaVec3 {
    float x, y, z;
};
struct CwaPopupEntry {
    unsigned char digits[12]; // +0x00
    CwaVec3 pos;              // +0x0C
    int color;                // +0x18
    CwaTimer timer;           // +0x1C..+0x2F
    unsigned char pad30[8];   // +0x30
    unsigned char active;     // +0x38
    unsigned char digitCount; // +0x39
    unsigned char pad3A[6];   // +0x3A (total 0x40)
};
struct CwaPopupMgr {
    unsigned char pad00[0x14];
    int cursor;               // +0x14
    unsigned char pad18[0x500 - 0x18];
    CwaPopupEntry popups[10]; // +0x500 (index 20 * 0x40)
};
extern CwaPopupMgr *g_CwaPopupMgr;
void __stdcall CwaSpawnPopupNumber(const CwaVec3 *pos, int value, int color);

// 4. 0x0040BFC0 (116B)
struct CwaBullet {
    unsigned char pad00[0xA2A];
    unsigned short state;     // +0xA2A
    unsigned char padA2C[0x1184 - 0xA2C];
    CwaTimer timer;           // +0x1184..+0x1197
};
int CwaBulletStartCancel(CwaBullet *b);

// 5. 0x004061E0 (118B)
struct CwaBgIns {
    int time;      // +0x00
    short opcode;  // +0x04
    short size;    // +0x06
    int arg0;      // +0x08
};
struct CwaBgMgr {
    unsigned char pad00[0x1C];
    CwaBgIns *scriptStart; // +0x1C
    unsigned char pad20[0x38 - 0x20];
    CwaTimer timer;        // +0x38..+0x4B
    CwaBgIns *curIns;      // +0x4C
};
extern CwaBgMgr *g_CwaBgMgr;
void CwaBgJumpToLabel(int labelId);

// 6. 0x00410EA0 (222B) & 8. 0x0045D2C0 (109B)
struct CwaAnmVm;
struct CwaAnmResRef {
    int slot;
};
struct CwaAnmEntry {
    unsigned char pad00[0x120];
    int valid; // +0x120
};
struct CwaAnmVm {
    unsigned char pad00[0x3F8];
    short pendingInterrupt; // +0x3F8
    unsigned char pad3FA[0x424 - 0x3FA];
    int alive;              // +0x424
    CwaAnmResRef *resPtr;   // +0x428
    int slotId;             // +0x42C
    unsigned char pad430[0x4B0 - 0x430];
    unsigned int flags4B0;  // +0x4B0
    unsigned char pad4B4[0x4C8 - 0x4B4];
    void (__fastcall *onInterrupt)(CwaAnmVm *vm, int interrupt); // +0x4C8
    unsigned char pad4CC[0x4E8 - 0x4CC];

    void Update();
};
struct CwaListNode {
    void *data;
    CwaListNode *next;
};
struct CwaAnmMgr {
    unsigned char pad00[0x4E90C0];
    CwaAnmEntry *entries[8]; // +0x4E90C0
    int slotIds[8];          // +0x4E90E0
    unsigned char pad4E9100[0x8B9704 - 0x4E9100];
    CwaListNode *worldList;  // +0x8B9704
    int pad8B9708;
    CwaListNode *uiList;     // +0x8B970C
};
extern CwaAnmMgr *g_CwaAnmMgr;

struct CwaEnemyBase {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5(int flag) = 0;
};
struct CwaChainElem {
    int pad00;
    unsigned int flags; // +0x04
};
struct CwaEnemyMgr {
    unsigned char pad00[0x08];
    CwaChainElem *chain1;   // +0x08
    CwaChainElem *chain2;   // +0x0C
    unsigned char pad10[0x5C - 0x10];
    int field5C;            // +0x5C
    unsigned char pad60[0xB8 - 0x60];
    CwaListNode *enemyList; // +0xB8
    unsigned char padBC[0xC4 - 0xBC];
    int fieldC4;            // +0xC4
};
void __stdcall CwaCleanupEnemies(CwaEnemyMgr *mgr);

// 7. 0x00405260 (154B)
struct CwaBgHeader {
    short count;
};
struct CwaBgPart {
    short type;    // +0x00
    short size;    // +0x02
    short pad04;   // +0x04
    short vmIndex; // +0x06
};
struct CwaBgObj {
    unsigned char pad00[3];
    unsigned char flags; // +0x03
    unsigned char pad04[0x1C - 4];
    CwaBgPart firstPart; // +0x1C
};
struct CwaStage {
    unsigned char pad00[0x10];
    CwaBgHeader *header; // +0x10
    CwaBgObj **objects;  // +0x14
    unsigned char pad18[0x1C8 - 0x18];
    CwaAnmVm *vmArray;   // +0x1C8
};
int CwaStageUpdateBg(CwaStage *stage);

// 8. 0x0045D2C0 (109B)
void CwaBroadcastInterrupt(CwaAnmVm *vms, unsigned int count, short interrupt);

} // namespace th128
