// The ANM VM update context plus the item entry rebind.
#include "../src/ItemVmReset.hpp"
namespace th128 { ItemVmBulletPool *g_ItemVmBulletPool; }
extern "C" int __stdcall AnmVmUpdateProbe(AnmVm *vm);
extern "C" int __stdcall ItemVmResetProbe(th128::ItemVmEntry *entry)
{
    th128::BindFontVmRange(reinterpret_cast<th128::FontVmView *>(entry + 3), entry->type, th128::g_ItemVmBulletPool->resource, entry->state);
    th128::RebindFontVm(th128::g_ItemVmBulletPool->resource, reinterpret_cast<th128::FontVmView *>(entry + 2), entry->type);
    return entry->RebindVm() + AnmVmUpdateProbe(entry[1].Vm());
}
