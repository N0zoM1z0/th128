#include "AnmVm.hpp"

namespace th128 {
int __stdcall SeekAnmFrame(AnmVm *vm, short frame);
}

extern "C" int __stdcall AnmSeekProbe(AnmVm *vm, short frame)
{
    return th128::SeekAnmFrame(vm, frame);
}
