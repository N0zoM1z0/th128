// The existing CleanSmallWaveB context plus the fog manager deletions.
#include "../src/CleanSmallWaveB.hpp"
namespace th128 { CsbFogMgr *DeleteFogManager(CsbFogMgr *fog); void DestroyFogManager(); }
extern "C" int __stdcall CleanSmallWaveBProbe(int a, int b);
extern "C" int __stdcall CleanSmallWaveBReleaseProbe(th128::CsbFogMgr *fog, int a)
{
    th128::DeleteFogManager(fog);
    th128::DestroyFogManager();
    return CleanSmallWaveBProbe(a, (int)fog);
}
