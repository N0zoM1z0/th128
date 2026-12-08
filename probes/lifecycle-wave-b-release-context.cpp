// The existing LifecycleWaveB context plus the out-of-line deletions.
#include "../src/LifecycleWaveBRelease.hpp"
extern "C" int __stdcall LifecycleWaveBProbe(int a, int b);
extern "C" int __stdcall LifecycleWaveBReleaseProbe(void **p, int a)
{
    th128::DeleteIceObj((th128::LwbIceObj *)p[0]);
    th128::DestroyIceObj();
    th128::DeletePauseOrReplay((th128::LwbPauseOrReplay *)p[1]);
    th128::DestroyPauseOrReplay();
    th128::DeleteSimpleChainOwner((th128::LwbSimpleChainOwner *)p[2]);
    th128::DeleteHelpInf((th128::LwbHelpInf *)p[3]);
    return LifecycleWaveBProbe(a, (int)p);
}
