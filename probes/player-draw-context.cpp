#include "../src/PlayerDraw.hpp"
typedef int (__fastcall *PlayerDrawCallbackFunction)(void *);
extern "C" int __stdcall PlayerDrawProbe(AnmVm *vm, AnmManager *manager, PlayerDrawCallbackFunction *callback)
{
    *callback = &th128::PlayerDrawCallback;
    return vm->Draw(manager);
}
