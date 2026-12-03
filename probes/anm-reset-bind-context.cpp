#include "AnmResetBind.hpp"

extern "C" int __stdcall AnmResetBindProbe(th128::AnmSpriteVm *vm, AnmResource *anm, int spriteId)
{
    return vm->ResetAndBind(anm, spriteId);
}
