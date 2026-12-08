// The enemy extension context plus the VM argument wrappers.
#include "../src/EclVmArgWrappers.hpp"
namespace th128 { struct EnemyExtensionActor; }
extern "C" int __stdcall EnemyExtensionProbe(th128::EnemyExtensionActor *actor);
extern "C" float __stdcall EclVmArgWrappersProbe(th128::EclRunVmArgs *runVm, EclVmArgs *vm, int index)
{
    int value = runVm->GetIntArg(index) + EnemyExtensionProbe(reinterpret_cast<th128::EnemyExtensionActor *>(runVm));
    return vm->GetFloatArg(index + 1) + (float)value + *vm->GetFloatArgPtr(index + 2);
}
