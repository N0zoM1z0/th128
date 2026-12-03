#include "MenuAnmResource.hpp"
#include "Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager;

extern "C" void __stdcall MenuAnmResourceProbe(th128::MenuAnmResource *resource, int scriptIndex, AnmId *out)
{
    *out = resource->CreateMenuVm(scriptIndex);
}
