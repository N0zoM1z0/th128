#include "EnemyScriptArgs.hpp"
#include "EnemyFrame.hpp"

extern "C" int __stdcall EclRunCallerProbe(th128::EclRunVm *, float);

extern "C" int __stdcall EnemyScriptArgsProbe(const th128::EnemyFrameData *enemy,
                                               int index, float deltaTime, float *floatOperand,
                                               float **floatDestination)
{
    int operand = th128::ReadEnemyIntArg(index, enemy);
    *floatOperand = th128::ReadEnemyFloatArg(index, enemy);
    *floatDestination = th128::ReadEnemyFloatArgPtr(index, enemy);
    return operand + EclRunCallerProbe(enemy->vm, deltaTime);
}
