// The enemy manager math context plus its teardown and both delete wrappers.
#include "../src/EnemyMgrMathHelpers.hpp"
extern "C" float __stdcall EnemyMgrCleanupProbe(EmEnemyMgr *mgr)
{
    EmEnemyMgrDtor(mgr + 1);
    mgr->DestroySelf();
    EmEnemyMgr::DestroyGlobal();
    return 0.0f;
}
