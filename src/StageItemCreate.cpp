#include "StageGameWave.hpp"
#include "CleanBatchE.hpp"

#include <new>
#include <string.h>

namespace th128 {
// Constructed form of the 0x24-byte item manager (SgwItemMgr is its
// destruction view).
struct SgwItemMgrObject
{
    unsigned int flags;                 // +0x00
    unsigned char unknown04[0x24 - 4];

    SgwItemMgrObject()
    {
        memset(this, 0, sizeof(*this));
        flags |= 2;
        g_SgwItemMgr = reinterpret_cast<SgwItemMgr *>(this);
    }
};
typedef char SgwItemMgrObjectSize[(sizeof(SgwItemMgrObject) == 0x24) ? 1 : -1];

// 0x00412020: allocate, construct and initialize the item manager; on
// failure tear it down and return null.
SgwItemMgr *CreateItemManager()
{
    SgwItemMgr *items = reinterpret_cast<SgwItemMgr *>(new SgwItemMgrObject());
    if (CbeInit411e50(reinterpret_cast<CbeObj411e50 *>(items)) != 0) {
        if (items != 0) {
            items->~SgwItemMgr();
            ::operator delete(items);
        }
        return 0;
    }
    return items;
}
}
