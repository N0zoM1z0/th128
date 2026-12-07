#include "FreezeBulletVm.hpp"
#include "Supervisor.hpp"

namespace th128 {

AnmId __stdcall FreezeCloneSource::CloneFreezeBulletVm() const
{
    g_Supervisor.EnterCriticalSection(9);
    AnmVm *vm = AllocateAnmVm();
    *vm = original;
    vm->flags |= 0x80000;
    vm->scriptState = 13;
    AnmId id = vm->RegisterWorldVmAtTail();
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}

}
