#include "AnmManager.hpp"

namespace th128 {
int __fastcall DrawLayer20(AnmManager *manager);
}

extern "C" int __stdcall AnmLayer20Probe(AnmManager *manager, unsigned int layer, int (__fastcall **callback)(AnmManager *))
{
    *callback = th128::DrawLayer20;
    return manager->DrawVmGroup(layer);
}
