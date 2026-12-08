// The laser base, lifecycle A and clean batch E contexts plus the Create.
namespace th128 { struct LaserMgrObject; LaserMgrObject *g_LaserMgrObject; LaserMgrObject *CreateLaserManager(); }
extern "C" int __stdcall LowFpuWaveBProbe(int a, int b);
extern "C" int __stdcall LifecycleWaveAProbe(int selector, int arg);
extern "C" int __stdcall CleanBatchEProbe(void **args, int mode);
extern "C" int __stdcall LaserMgrCreateProbe(void **args, int mode)
{
    th128::LaserMgrObject *lasers = th128::CreateLaserManager();
    return LowFpuWaveBProbe(mode, (int)lasers) + LifecycleWaveAProbe(mode, (int)args) + CleanBatchEProbe(args, mode);
}
