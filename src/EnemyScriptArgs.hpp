#pragma once

namespace th128 {
struct EnemyFrameData;
int ReadEnemyIntArg(int index, const EnemyFrameData *enemy);
float ReadEnemyFloatArg(int index, const EnemyFrameData *enemy);
float *ReadEnemyFloatArgPtr(int index, const EnemyFrameData *enemy);
int *ReadEnemyIntArg0Ptr(const EnemyFrameData *enemy);
}
