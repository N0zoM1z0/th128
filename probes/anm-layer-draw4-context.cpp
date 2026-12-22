// The layer callback is registered by address, so it keeps the fastcall ABI.
#include "../src/AnmManager.hpp"
int __fastcall AmcDraw4(void *context);
typedef int (__fastcall *LayerDrawFn)(void *);
LayerDrawFn volatile g_LayerDraw4;
extern "C" int __stdcall SupervisorFrameProbe(int, int, int);
extern "C" int __stdcall LayerDraw4Probe(AnmManager *manager)
{
    g_LayerDraw4 = AmcDraw4;
    return g_LayerDraw4(manager) + manager->DrawVmGroup(5) + SupervisorFrameProbe(1, 2, 3);
}
