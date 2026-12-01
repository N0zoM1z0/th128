#include "../src/EnemyFrame.hpp"
extern "C" int __stdcall EnemyFrameProbe(th128::EnemyFrameData *data) {
    return data->Update();
}
