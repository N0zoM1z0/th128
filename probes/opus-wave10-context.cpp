#include "../src/OpusWave10.hpp"
#include "../src/Supervisor.hpp"
#include "../src/ThreadInf.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
int g_ThreadFlag4B4D8C = 0;
unsigned int *g_Ow10ProbeSupervisorFlagsAddr = &g_Supervisor.flags;
CRITICAL_SECTION *g_Ow10ProbeCsAddr = g_Supervisor.criticalSections;
unsigned char *g_Ow10ProbeLockDepthAddr = g_Supervisor.lockDepths;
Chain **g_Ow10ProbeChainAddr = &g_Chain;

extern "C" int __stdcall OpusWave10Probe(th128::Ow10ScreenEffect *e0, th128::Ow10ScreenEffect *e1, int a, ChainCallback cb) {
    e0->Start(a, a + 1, a + 2, a + 3, a + 4, a + 5);
    e1->Start(a + 1, a, a + 3, a + 2, a + 5, a + 4);
    g_Chain->CreateAndRegisterCalcImmediate(cb, e0, a);
    g_Chain->CreateAndRegisterDrawImmediate(cb, e1, a + 1);
    return a;
}
