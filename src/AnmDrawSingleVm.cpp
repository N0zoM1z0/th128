#include "AnmHelpers.hpp"
#include "AnmManager.hpp"

namespace AnmHelpers {

void __stdcall DrawSingleVm(AnmVm *vm)
{
    vm->Draw(g_AnmManager);
}

} // namespace AnmHelpers
