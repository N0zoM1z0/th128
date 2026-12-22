// The query has no caller in the game; keep its arguments live here.
#include "../src/EnemyMgrMathHelpers.hpp"

namespace th128 {
int __stdcall MarkEnemiesInBox(const EmVec2 *center, const EmVec2 *size, EmEnemyMgr *manager);
}

extern "C" int __stdcall EnemyBoxMarkProbe(const EmVec2 *center,
    const EmVec2 *size, EmEnemyMgr *manager)
{
    return th128::MarkEnemiesInBox(center, size, manager);
}
