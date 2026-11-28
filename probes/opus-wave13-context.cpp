#include "../src/OpusWave13.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow13ProbeAnmMgrAddr = &g_AnmManager;

extern "C" int __stdcall OpusWave13Probe(AnmId *a, AnmId *b, float f, int n) {
    using namespace th128;
    Ow13StopInterrupt1(a); Ow13StopInterrupt1(b);
    Ow13StopInterrupt2(a); Ow13StopInterrupt2(b);
    Ow13StopInterrupt3(a); Ow13StopInterrupt3(b);
    Ow13StopInterrupt8(a); Ow13StopInterrupt8(b);
    Ow13StopInterrupt6(a); Ow13StopInterrupt6(b);
    Ow13StopGuiPrimaryLabel(); Ow13StopGuiPrimaryLabel();
    Ow13StopAsciiPauseVm(); Ow13StopAsciiPauseVm();
    int r = Ow13IsVmAlive6C((Ow13IdAt6C *)a) + Ow13IsVmAlive6C((Ow13IdAt6C *)b);
    r += Ow13IsVmAlive(a) + Ow13IsVmAlive(b);
    Ow13ResolveVm12A8((Ow13IdAt12A8 *)a); Ow13ResolveVm12A8((Ow13IdAt12A8 *)b);
    Ow13SetVmScaleById(a, f); Ow13SetVmScaleById(b, f + 1.0f);
    AnmId other = { (unsigned int)n };
    g_AnmManager->StopVmById(other, (short)n);
    if (((AnmManager *)b)->GetVmById(other) != 0) {
        return 2;
    }
    return r;
}
