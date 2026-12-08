// The existing StageGameWave context plus the item manager deletions.
#include "../src/StageGameWave.hpp"
namespace th128 { SgwItemMgr *DeleteItemManager(SgwItemMgr *items); void DestroyItemManager(); }
extern "C" int __stdcall StageGameWaveProbe(int selector, int arg);
extern "C" int __stdcall StageItemReleaseProbe(th128::SgwItemMgr *items, int a)
{
    th128::DeleteItemManager(items);
    th128::DestroyItemManager();
    return StageGameWaveProbe(a, (int)items);
}
