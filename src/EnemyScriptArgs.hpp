#pragma once

namespace th128 {
struct EnemyFrameData;
int ReadEnemyIntArg(const EnemyFrameData *enemy, int index);
float ReadEnemyFloatArg(const EnemyFrameData *enemy, int index);
float *ReadEnemyFloatArgPtr(const EnemyFrameData *enemy, int index);
int *ReadEnemyIntArg0Ptr(const EnemyFrameData *enemy);
}
