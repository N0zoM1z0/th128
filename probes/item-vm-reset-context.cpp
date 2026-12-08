// The ANM VM update context plus the item entry rebind.
#include "../src/ItemVmReset.hpp"
namespace th128 { ItemVmBulletPool *g_ItemVmBulletPool; }
extern "C" int __stdcall AnmVmUpdateProbe(AnmVm *vm);
extern "C" int __stdcall ItemVmResetProbe(th128::ItemVmEntry *entry)
{
    return entry->RebindVm() + AnmVmUpdateProbe(entry[1].Vm());
}
