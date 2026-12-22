#include "../src/SmallWave01.hpp"
#include "../src/LzssStreamHelpers.hpp"
#include <windows.h>

namespace th128 {

Sw1EnemyMgr *g_Sw1EnemyMgr;
LsSurfaceGlobal g_LsSurface;
Sw1AnmMgr *g_Sw1AnmMgr;
Sw1Gui *g_Sw1Gui;
Sw1SupCfg g_Sw1SupCfg;
Sw1SupFlags g_Sw1SupFlags;
Sw1GameState *g_Sw1GameState;
volatile int g_Sw1Sink;

__declspec(noinline) Sw1AnmVm *__stdcall Sw1FindAnmVm(Sw1AnmMgr *mgr, int id) {
    volatile void *p = (void *)&id;
    g_Sw1Sink += (int)mgr + id + (int)p;
    Sleep(1);
    return (Sw1AnmVm *)mgr;
}

__declspec(noinline) void Sw1ReadSupCfg(Sw1SupCfg *cfg) {
    cfg->flag20 ^= 1;
    g_Sw1SupFlags.bit10 ^= 1;
    g_Sw1SupFlags.bit11 ^= 1;
    g_Sw1Sink += (int)cfg;
    Sleep(1);
}

__declspec(noinline) int Sw1EnemyTickImpl(Sw1Enemy *e) {
    int s = g_Sw1Sink;
    Sleep(1);
    g_Sw1Sink += (int)e + s;
    return g_Sw1Sink;
}

} // namespace th128

inline void *__cdecl operator new(unsigned int, void *p) { return p; }

extern "C" int __stdcall SmallWave01Probe(void *p0, void *p1, int a, int b) {
    th128::Sw1UnlinkEnemy((th128::Sw1Enemy *)p0);
    th128::Sw1UnlinkEnemy((th128::Sw1Enemy *)p1);

    th128::Sw1Fill4444((unsigned int)a);
    th128::Sw1Fill4444((unsigned int)b);

    th128::Sw1InitChainPair((th128::Sw1ChainPair *)p0);
    th128::Sw1InitChainPair((th128::Sw1ChainPair *)p1);

    int r = th128::Sw1IsAnmVmValid((th128::Sw1AnmVm *)p0);
    r += th128::Sw1IsAnmVmValid((th128::Sw1AnmVm *)p1);

    th128::Sw1SetBossTimer(a, 0, b);
    th128::Sw1SetBossTimer(b, 1, a);

    th128::Sw1Vec2i *v = th128::Sw1Div100Vec2((th128::Sw1Vec2i *)p0, (const th128::Sw1Vec2i *)p1);
    v = th128::Sw1Div100Vec2((th128::Sw1Vec2i *)p1, (const th128::Sw1Vec2i *)p0);

    th128::Sw1InitReplayHeader((th128::Sw1ReplayHeader *)p0);
    th128::Sw1InitReplayHeader((th128::Sw1ReplayHeader *)p1);

    th128::Sw1SelectChildSetBit2((th128::Sw1UiObj *)p0, a);
    th128::Sw1SelectChildSetBit2((th128::Sw1UiObj *)p1, b);

    th128::Sw1SelectChildClrBit2((th128::Sw1UiObj2 *)p0, a, b);
    th128::Sw1SelectChildClrBit2((th128::Sw1UiObj2 *)p1, b, a);

    const char *s = th128::Sw1CopySjisLine((const char *)p0, (char *)p1, a);
    s = th128::Sw1CopySjisLine((const char *)p1, (char *)p0, b);

    th128::Sw1SyncSupFlagsA();
    th128::Sw1SyncSupFlagsA();
    th128::Sw1SyncSupFlagsB();
    th128::Sw1SyncSupFlagsB();

    th128::Sw1ItemObj *it1 = new (p0) th128::Sw1ItemObj();
    th128::Sw1ItemObj *it2 = new (p1) th128::Sw1ItemObj();

    void *q1 = th128::Sw1GetEclIntPtrFromEnemy((th128::Sw1EnemyData *)p0);
    void *q2 = th128::Sw1GetEclIntPtrFromEnemy((th128::Sw1EnemyData *)p1);
    void *q3 = th128::Sw1GetEclIntPtr((th128::Sw1EclVm *)p0);
    void *q4 = th128::Sw1GetEclIntPtr((th128::Sw1EclVm *)p1);

    r += th128::Sw1EnemyTickGate((th128::Sw1Enemy *)p0);
    r += th128::Sw1EnemyTickGate((th128::Sw1Enemy *)p1);

    return r + (int)v + (int)s + (int)it1 + (int)it2 + (int)q1 + (int)q2 + (int)q3 + (int)q4 + th128::g_Sw1Sink;
}
