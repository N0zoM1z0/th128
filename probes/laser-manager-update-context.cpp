// The real callback table that CbeInit429ea0 registers, plus the draw hook.
#include "../src/ItemLaserHelpers.hpp"
int __fastcall CbeCb42a370(void *arg);
typedef int (__fastcall *LaserManagerCallback)(void *);
volatile LaserManagerCallback g_LaserManagerCalcCallback = &CbeCb42a370;
extern "C" int __stdcall LaserManagerUpdateProbe(IlLaserMgr *manager)
{
    return g_LaserManagerCalcCallback(manager) + manager->DrawHook();
}
