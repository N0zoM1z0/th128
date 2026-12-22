// The draw path is reached from AnmVm::Draw; the probe supplies a caller.
#include "../src/AnmDraw.hpp"
#include "../src/AnmManager.hpp"
#include "../src/Supervisor.hpp"

namespace AnmDrawLeaf
{
    int __stdcall WorldMatrixSprite(AnmVm *, AnmManager *);
}

Supervisor g_Supervisor;
AnmManager *g_AnmManager;

extern "C" int __stdcall AnmDrawWorldProbe(AnmVm *vm)
{
    return AnmDrawLeaf::WorldMatrixSprite(vm, g_AnmManager);
}
