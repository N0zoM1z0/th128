#include "../src/TinyWave01.hpp"
#include <windows.h>

namespace th128 {

char g_Tw1DecryptBuf[256];
int g_Tw1Score4B4CDC;
Tw1Gui *g_Tw1Gui;
int g_Tw1CurScore;
int g_Tw1HighScore;
Tw1GameState *g_Tw1GameState;
char g_Tw1LogBuf[0x2000];
char *g_Tw1LogPtr;
char g_Tw1LogFlag;
unsigned char g_Tw1StageMode;
int g_Tw1PairA;
int g_Tw1PairB;
volatile int g_Tw1Sink;

__declspec(noinline) int Tw1BulletMgrTick(void *self) {
    g_Tw1Sink += (int)self;
    Sleep(1);
    return g_Tw1Sink;
}

__declspec(noinline) int Tw1LaserMgrTick(void *self) {
    g_Tw1Sink += (int)self + 1;
    Sleep(1);
    return g_Tw1Sink;
}

__declspec(noinline) int Tw1ItemMgrTick() {
    g_Tw1Sink += 2;
    Sleep(1);
    return g_Tw1Sink;
}

} // namespace th128

#define FORCE_NOINLINE(fn) (th128::g_Tw1Sink += (int)(void *)&(fn))

extern "C" int __stdcall TinyWave01Probe(void *p0, void *p1, int a, int b) {
    char *s = th128::Tw1DecryptString((const char *)p0);
    s = th128::Tw1DecryptString((const char *)p1);
    int r = (int)s;
    r += th128::Tw1CalcMotivationTier();
    r += th128::Tw1CalcMotivationTier();
    r += th128::Tw1FillVertexColors((th128::Tw1Vertex28 *)p0, (th128::Tw1Vm3F0 *)p1, a);
    r += th128::Tw1FillVertexColors((th128::Tw1Vertex28 *)p1, (th128::Tw1Vm3F0 *)p0, b);
    r += th128::Tw1ClampCursor((th128::Tw1Menu *)p0, a);
    r += th128::Tw1ClampCursor((th128::Tw1Menu *)p1, b);
    th128::Tw1SyncHighScore();
    th128::Tw1SyncHighScore();
    th128::Tw1SetInterrupt((th128::Tw1Enemy *)p0, a, b, a + 1);
    th128::Tw1SetInterrupt((th128::Tw1Enemy *)p1, b, a, b + 1);
    th128::Tw1AddPixelColor((unsigned int *)p0, (const th128::Tw1Pixel8888 *)p1, (unsigned int *)p0);
    th128::Tw1AddPixelColor((unsigned int *)p1, (const th128::Tw1Pixel8888 *)p0, (unsigned int *)p1);
    r += th128::Tw1BulletMgrTickGate(p0);
    r += th128::Tw1BulletMgrTickGate(p1);
    r += th128::Tw1LaserMgrTickGate(p0);
    r += th128::Tw1LaserMgrTickGate(p1);
    r += th128::Tw1ItemMgrTickGate();
    r += th128::Tw1ItemMgrTickGate();
    r += (int)th128::Tw1ResetLogBuf();
    r += (int)th128::Tw1ResetLogBuf();
    th128::Tw1Vec3iSub((const th128::Tw1Vec3i *)p0, (const th128::Tw1Vec3i *)p1, (th128::Tw1Vec3i *)p0);
    th128::Tw1Vec3iSub((const th128::Tw1Vec3i *)p1, (const th128::Tw1Vec3i *)p0, (th128::Tw1Vec3i *)p1);
    th128::Tw1Vec3iAdd((const th128::Tw1Vec3i *)p0, (const th128::Tw1Vec3i *)p1, (th128::Tw1Vec3i *)p0);
    th128::Tw1Vec3iAdd((const th128::Tw1Vec3i *)p1, (const th128::Tw1Vec3i *)p0, (th128::Tw1Vec3i *)p1);
    th128::Tw1Zero8Dwords((int *)p0);
    th128::Tw1Zero8Dwords((int *)p1);
    r += (int)th128::Tw1AnmAllocQuad((th128::Tw1AnmMgr *)p0);
    r += (int)th128::Tw1AnmAllocQuad((th128::Tw1AnmMgr *)p1);
    th128::Tw1SetBit3((th128::Tw1Flags90 *)p0, a);
    th128::Tw1SetBit3((th128::Tw1Flags90 *)p1, b);
    th128::Tw1SetBit1A((th128::Tw1Flags90 *)p0, a);
    th128::Tw1SetBit1A((th128::Tw1Flags90 *)p1, b);
    th128::Tw1SetBit1B((th128::Tw1Flags438EC *)p0, a);
    th128::Tw1SetBit1B((th128::Tw1Flags438EC *)p1, b);
    th128::Tw1Vec2iAddAssign((th128::Tw1Vec2i *)p0, (const th128::Tw1Vec2i *)p1, (th128::Tw1Vec2i *)p0);
    th128::Tw1Vec2iAddAssign((th128::Tw1Vec2i *)p1, (const th128::Tw1Vec2i *)p0, (th128::Tw1Vec2i *)p1);
    th128::Tw1Vec2iAssign((th128::Tw1Vec2i *)p0, (const th128::Tw1Vec2i *)p1, (th128::Tw1Vec2i *)p0);
    th128::Tw1Vec2iAssign((th128::Tw1Vec2i *)p1, (const th128::Tw1Vec2i *)p0, (th128::Tw1Vec2i *)p1);
    th128::Tw1Vec2iScale(a, (const th128::Tw1Vec2i *)p1, (th128::Tw1Vec2i *)p0);
    th128::Tw1Vec2iScale(b, (const th128::Tw1Vec2i *)p0, (th128::Tw1Vec2i *)p1);
    r += th128::Tw1CheckStageMode();
    r += th128::Tw1CheckStageMode();
    th128::Tw1UnpackRgbBytes((const unsigned char *)p1, (th128::Tw1Vec3i *)p0);
    th128::Tw1UnpackRgbBytes((const unsigned char *)p0, (th128::Tw1Vec3i *)p1);
    th128::Tw1SaveGlobalPair10((th128::Tw1PairObj *)p0);
    th128::Tw1SaveGlobalPair10((th128::Tw1PairObj *)p1);
    th128::Tw1SaveGlobalPair18((th128::Tw1PairObj *)p0);
    th128::Tw1SaveGlobalPair18((th128::Tw1PairObj *)p1);
    return r + th128::g_Tw1Sink;
}
