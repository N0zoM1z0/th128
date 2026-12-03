#include "AnmVm.hpp"

namespace th128 {

int __stdcall SeekAnmFrame(AnmVm *vm, short frame)
{
    if (vm->stopCallback != NULL)
        vm->stopCallback(vm, frame);
    vm->currentFrame = frame;
    return vm->Update();
}

} // namespace th128
