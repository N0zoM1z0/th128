#include "EnemyMgrMathHelpers.hpp"
#include "Chain.hpp"
#include "ZunTimer.hpp"

// Initialization view of the 0xCC-byte enemy manager.
struct EmEnemyMgrInitView
{
    unsigned int flags;                         // +0x00
    unsigned int unknown04;
    ChainElem *calcElem;                        // +0x08
    ChainElem *drawElem;                        // +0x0C
    unsigned char unknown10[0x80 - 0x10];
    void *bulletResource;                       // +0x80
    unsigned char unknown84[0xA0 - 0x84];
    ZunTimer timer;                             // +0xA0
    EmSub1098B *script;                         // +0xB4
};
typedef char EmEnemyMgrInitTimer[(offsetof(EmEnemyMgrInitView, timer) == 0xA0) ? 1 : -1];
typedef char EmEnemyMgrInitScript[(offsetof(EmEnemyMgrInitView, script) == 0xB4) ? 1 : -1];

// Script registry slot 2 loads a file by name.
struct EmScriptRegistryVtbl
{
    void *slot0;
    void *slot1;
    int (__thiscall *load)(EmSub1098B *self, const char *path);
};

struct EmBulletPoolView
{
    unsigned char unknown000[0x8A7F9C];
    void *resource;                             // +0x8A7F9C
};
extern EmBulletPoolView *g_EmBulletPool;        // 0x004B8930

int __fastcall EmEnemyMgrOnCalc(void *mgr);     // 0x00415A20

// 0x00415310: bind the bullet animation, load the enemy script file and
// register the manager's calc (0x15) and draw entries; resets its timer.
int __stdcall EmEnemyMgrInit(EmEnemyMgr *manager, const char *path)
{
    EmEnemyMgrInitView *mgr = reinterpret_cast<EmEnemyMgrInitView *>(manager);
    mgr->bulletResource = g_EmBulletPool->resource;
    mgr->script = new EmSub1098B();
    static_cast<EmScriptRegistryVtbl *>(mgr->script->vtbl)->load(mgr->script, path);

    ChainElem *calc = new ChainElem();
    calc->SetCallback(EmEnemyMgrOnCalc);
    calc->arg = mgr;
    calc->flags = (calc->flags & ~2u) | 1u;
    g_Chain->RegisterCalc(calc, 0x15);
    mgr->calcElem = calc;

    ChainElem *draw = new ChainElem();
    draw->SetCallback(reinterpret_cast<ChainCallback>(EmRet1_415A60));
    draw->arg = mgr;
    draw->flags = (draw->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(draw, 0x15);
    mgr->drawElem = draw;

    mgr->timer.Initialize();
    mgr->timer.currentF = 0.0f;
    mgr->timer.current = 0;
    mgr->timer.previous = -1;
    return 0;
}
