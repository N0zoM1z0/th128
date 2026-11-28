#include "../src/OpusWave21.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow21ProbeAnmMgrAddr = &g_AnmManager;

extern "C" int __stdcall OpusWave21Probe(th128::Ow21PauseMenu *a, th128::Ow21PauseMenu *b, int n) {
    a->LeaveTo15();
    b->LeaveTo15();
    a->LeaveTo1C();
    b->LeaveTo1C();
    AnmId other = { (unsigned int)n };
    g_AnmManager->StopVmById(other, (short)n);
    if (((AnmManager *)b)->GetVmById(other) != 0) {
        return 2;
    }
    return n;
}
