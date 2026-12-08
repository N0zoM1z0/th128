// The enemy manager math context plus its teardown and both delete wrappers.
#include "../src/EnemyMgrMathHelpers.hpp"
struct EmBulletPoolView;
EmBulletPoolView *g_EmBulletPool;
extern "C" float __stdcall EnemyMgrCleanupProbe(EmEnemyMgr *mgr)
{
    EmEnemyMgrDtor(mgr + 1);
    mgr->DestroySelf();
    EmEnemyMgr::DestroyGlobal();
    EmEnemyMgr::Create(reinterpret_cast<const char *>(mgr + 2));
    return 0.0f;
}
