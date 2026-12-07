#include "FreezeBulletVm.hpp"

extern "C" void __stdcall CloneFreezeProbe(const th128::FreezeCloneSource *source, AnmId *dest)
{
    *dest = source->CloneFreezeBulletVm();
}
