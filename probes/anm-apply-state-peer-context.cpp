#include "AnmDraw.hpp"

namespace AnmDrawLeaf {
void __stdcall ApplyStatePeer(AnmVm *vm, AnmManager *manager);
}

extern "C" void __stdcall AnmApplyStatePeerProbe(AnmVm *vm, AnmManager *manager)
{
    AnmDrawLeaf::ApplyStatePeer(vm, manager);
}
