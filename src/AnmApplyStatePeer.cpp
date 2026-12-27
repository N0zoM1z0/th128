#include "AnmDraw.hpp"

namespace AnmDrawLeaf {

void __stdcall ApplyStatePeer(AnmVm *vm, AnmManager *manager)
{
    ApplyState(manager, vm);
}

} // namespace AnmDrawLeaf
