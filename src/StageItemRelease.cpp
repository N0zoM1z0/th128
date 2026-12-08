#include "StageGameWave.hpp"

#include <new>

namespace th128 {
// 0x00412080: destroy and free an item manager, returning the pointer.
SgwItemMgr *DeleteItemManager(SgwItemMgr *items)
{
    items->~SgwItemMgr();
    ::operator delete(items);
    return items;
}

// 0x004120A0: delete the global item manager (0x004B8940).
void DestroyItemManager()
{
    SgwItemMgr *items = g_SgwItemMgr;
    if (items != 0) {
        items->~SgwItemMgr();
        ::operator delete(items);
    }
}
}
