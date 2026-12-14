#include "../src/PlayerShotPool.hpp"
#include "../src/AnmVm.hpp"

// Keep both original direct users of the view-corner dispatcher live.
extern "C" int __stdcall AnmShotViewProbe(th128::PlayerShotSlot *shot, AnmVm *vm) {
    if (shot != 0)
        return shot->Tick();
    return vm->Update();
}
