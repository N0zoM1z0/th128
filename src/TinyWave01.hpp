#pragma once

namespace th128 {

struct Tw1Vec2i {
    int x, y;
};
struct Tw1Vec3i {
    int x, y, z;
};

// 1. 0x00424A30 (41B)
extern char g_Tw1DecryptBuf[256];
char *Tw1DecryptString(const char *src);

// 2. 0x00425A10 (38B)
extern int g_Tw1Score4B4CDC;
int Tw1CalcMotivationTier();

// 3. 0x00461570 (34B)
struct Tw1Vertex28 {
    unsigned char pad00[0x10];
    unsigned int color; // +0x10
    unsigned char pad14[0x08]; // total 0x1C
};
struct Tw1Vm3F0 {
    unsigned char pad00[0x3F0];
    unsigned int color; // +0x3F0
};
int Tw1FillVertexColors(Tw1Vertex28 *verts, Tw1Vm3F0 *vm, int count);

// 4. 0x00411CE0 (33B)
struct Tw1Menu {
    int cur;   // +0x00
    int pad04; // +0x04
    int count; // +0x08
};
int Tw1ClampCursor(Tw1Menu *m, int val);

// 5. 0x00436250 (33B)
struct Tw1Gui {
    unsigned char pad00[0x58FC];
    int dispScore; // +0x58FC
};
extern Tw1Gui *g_Tw1Gui;
extern int g_Tw1CurScore;
extern int g_Tw1HighScore;
void Tw1SyncHighScore();

// 6. 0x0041DE30 (30B)
struct Tw1Interrupt {
    int hp;
    int time;
    int hpSub;
    int timeSub;
};
struct Tw1Enemy {
    unsigned char pad00[0x50C4];
    Tw1Interrupt interrupts[8]; // +0x50C4
};
void Tw1SetInterrupt(Tw1Enemy *e, int idx, int time, int sub);

// 7. 0x00451970 (30B)
struct Tw1Pixel8888 {
    unsigned char b, g, r, a;
};
void Tw1AddPixelColor(unsigned int *sums, const Tw1Pixel8888 *px, unsigned int *count);

// 8, 9, 14. 0x004091D0 (29B), 0x004293A0 (29B), 0x00442070 (26B)
struct Tw1GameState {
    unsigned char pad00[0x60];
    unsigned int flags60;
};
extern Tw1GameState *g_Tw1GameState;
int Tw1BulletMgrTick(void *self);
int Tw1LaserMgrTick(void *self);
int Tw1ItemMgrTick();
int Tw1BulletMgrTickGate(void *self);
int Tw1LaserMgrTickGate(void *self);
int Tw1ItemMgrTickGate();

// 10. 0x0046C280 (28B)
extern char g_Tw1LogBuf[0x2000];
extern char *g_Tw1LogPtr;
extern char g_Tw1LogFlag;
char *Tw1ResetLogBuf();

// 11, 12. 0x0045DF50 (27B), 0x0045DFB0 (27B)
void Tw1Vec3iSub(const Tw1Vec3i *b, const Tw1Vec3i *a, Tw1Vec3i *out);
void Tw1Vec3iAdd(const Tw1Vec3i *a, const Tw1Vec3i *b, Tw1Vec3i *out);

// 13. 0x00411DE0 (26B)
void Tw1Zero8Dwords(int *p);

// 15. 0x0045F0D0 (25B)
struct Tw1AnmMgr {
    unsigned char pad00[0x4E96EC];
    int quadCount; // +0x4E96EC
    unsigned char pad4E96F0[0x8696F0 - 0x4E96F0];
    void *quadPtr; // +0x8696F0
};
void *Tw1AnmAllocQuad(Tw1AnmMgr *mgr);

// 16, 23, 24. 0x004275F0 (23B), 0x00427610 (19B), 0x0043A380 (19B)
struct Tw1BitFlags {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int rest : 28;
};
struct Tw1Flags90 {
    unsigned char pad00[0x90];
    Tw1BitFlags f; // +0x90
};
struct Tw1Flags438EC {
    unsigned char pad00[0x438EC];
    Tw1BitFlags f; // +0x438EC
};
void Tw1SetBit3(Tw1Flags90 *o, int v);
void Tw1SetBit1A(Tw1Flags90 *o, int v);
void Tw1SetBit1B(Tw1Flags438EC *o, int v);

// 17, 18, 25. 0x0043E2F0 (23B), 0x0043E480 (23B), 0x0043E350 (19B)
void Tw1Vec2iAddAssign(Tw1Vec2i *lhs, const Tw1Vec2i *rhs, Tw1Vec2i *out);
void Tw1Vec2iAssign(Tw1Vec2i *lhs, const Tw1Vec2i *rhs, Tw1Vec2i *out);
void Tw1Vec2iScale(int s, const Tw1Vec2i *in, Tw1Vec2i *out);

// 19. 0x00434950 (20B)
extern unsigned char g_Tw1StageMode;
int Tw1CheckStageMode();

// 20. 0x0045E430 (20B)
void Tw1UnpackRgbBytes(const unsigned char *rgb, Tw1Vec3i *out);

// 21, 22. 0x0041ED90 (19B), 0x0041EDB0 (19B)
struct Tw1PairObj {
    unsigned char pad00[0x10];
    int a10;
    int b14;
    int a18;
    int b1C;
};
extern int g_Tw1PairA;
extern int g_Tw1PairB;
void Tw1SaveGlobalPair10(Tw1PairObj *o);
void Tw1SaveGlobalPair18(Tw1PairObj *o);

} // namespace th128
