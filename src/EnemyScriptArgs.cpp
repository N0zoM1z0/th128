#include "EnemyScriptArgs.hpp"
#include "EnemyFrame.hpp"

namespace th128 {
int ReadEnemyIntArg(int index, const EnemyFrameData *enemy)
{
    EclRunVm *vm = enemy->vm;
    return vm->activeContext->GetIntArg(index);
}
}
