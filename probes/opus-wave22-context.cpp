#include "../src/OpusWave22.hpp"
#include "../src/OpusWave10.hpp"
#include "../src/Supervisor.hpp"
#include "../src/ThreadInf.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow22ProbeAnmMgrAddr = &g_AnmManager;
int g_ThreadFlag4B4D8C = 0;
unsigned int *g_Ow22ProbeSupervisorFlagsAddr = &g_Supervisor.flags;
CRITICAL_SECTION *g_Ow22ProbeCsAddr = g_Supervisor.criticalSections;
unsigned char *g_Ow22ProbeLockDepthAddr = g_Supervisor.lockDepths;
Chain **g_Ow22ProbeChainAddr = &g_Chain;

extern "C" int __stdcall OpusWave22Probe(th128::Ow10ScreenEffect *e0, th128::Ow10ScreenEffect *e1, int a, ChainCallback cb) {
    e0->Start(a, a + 1, a + 2, a + 3, a + 4, a + 5);
    e1->Start(a + 1, a, a + 3, a + 2, a + 5, a + 4);
    g_Chain->CreateAndRegisterCalcImmediate(cb, e0, a);
    g_Chain->CreateAndRegisterDrawImmediate(cb, e1, a + 1);
    g_Chain->CreateAndRegisterCalc(cb, e0, a);
    g_Chain->CreateAndRegisterDraw(cb, e1, a + 1);
    a += ((th128::Ow22BulletManager *)e0)->Initialize() + ((th128::Ow22BulletManager *)e1)->Initialize();
    a += th128::Ow22PreloadFrontAnm() + th128::Ow22PreloadBulletAnm();
    a += th128::Ow22PreloadFrontAndBulletAnm();
    a += (int)AnmManager::PreloadAnm(a, (const char *)e0);
    g_GameErrorContext.Log((const char *)e1, a);
    return a;
}
