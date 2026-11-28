#include "../src/OpusWave19.hpp"
#include "../src/OpusWave10.hpp"
#include "../src/Supervisor.hpp"
#include "../src/ThreadInf.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow19ProbeAnmMgrAddr = &g_AnmManager;
int g_ThreadFlag4B4D8C = 0;
unsigned int *g_Ow19ProbeSupervisorFlagsAddr = &g_Supervisor.flags;
CRITICAL_SECTION *g_Ow19ProbeCsAddr = g_Supervisor.criticalSections;
unsigned char *g_Ow19ProbeLockDepthAddr = g_Supervisor.lockDepths;
Chain **g_Ow19ProbeChainAddr = &g_Chain;

extern "C" int __stdcall OpusWave19Probe(th128::Ow10ScreenEffect *e0, th128::Ow10ScreenEffect *e1, int a, ChainCallback cb) {
    e0->Start(a, a + 1, a + 2, a + 3, a + 4, a + 5);
    e1->Start(a + 1, a, a + 3, a + 2, a + 5, a + 4);
    g_Chain->CreateAndRegisterCalcImmediate(cb, e0, a);
    g_Chain->CreateAndRegisterDrawImmediate(cb, e1, a + 1);
    a += ((th128::Ow19DrawOwner *)e0)->RegisterDraw() + ((th128::Ow19DrawOwner *)e1)->RegisterDraw();
    a += ((th128::Ow19TimedPair *)e0)->Register() + ((th128::Ow19TimedPair *)e1)->Register();
    g_Chain->CreateAndRegisterCalc(cb, e0, a);
    g_Chain->CreateAndRegisterDraw(cb, e1, a + 1);
    a += th128::Ow19ReleaseFrontAnm() + th128::Ow19ReleaseBulletAnm() + th128::Ow19ReleaseStageAnms();
    th128::Ow19ReleaseSlot1Anm();
    g_AnmManager->ReleaseAnm((unsigned int)a);
    return a;
}
