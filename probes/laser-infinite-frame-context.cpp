// The update slot is reached through the infinite laser vtable.
#include "../src/EnemyFrame.hpp"
#include "../src/LaserInfiniteFrame.hpp"
#include "../src/LowFpuWaveB.hpp"

float g_LfbTimeScale;

extern "C" int __stdcall LaserInfiniteFrameProbe(int)
{
    th128::LaserInfiniteFrame *laser = new th128::LaserInfiniteFrame;
    return laser->Update();
}
