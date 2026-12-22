#include "AnmManager.hpp"
#include "ItemLaserHelpers.hpp"

// The two VM positions are the screen-space positions used for this draw,
// distinct from the item's playfield position.
namespace {
struct ItemDrawSlot {
    AnmVm animation;
    AnmVm topMarker;
    AnmId markerVm;
    ZunVec3 position;
    unsigned char motion[0xA18 - 0x9E0];
    int state;
    int kind;
    int drewTopMarker;
    unsigned char remainder[0xA40 - 0xA24];
};
struct ItemDrawPool {
    unsigned char header[0x14];
    ItemDrawSlot slots[700];
};
static_assert(sizeof(ItemDrawSlot) == 0xA40 &&
    offsetof(ItemDrawSlot, position) == 0x9D4 &&
    offsetof(ItemDrawSlot, state) == 0xA18 &&
    offsetof(ItemDrawSlot, drewTopMarker) == 0xA20, "item draw slot layout");
}

__declspec(noinline) int IlItemMgrDraw(IlItemMgr *manager) {
    ItemDrawPool *pool = reinterpret_cast<ItemDrawPool *>(manager);
    ItemDrawSlot *slot = pool->slots;
    for (int remaining = _countof(pool->slots); remaining != 0; --remaining, ++slot) {
        ItemDrawSlot &item = *slot;
        if (item.state == 0 || (item.animation.flags & 1u) == 0)
            continue;

        ZunVec3 &screen = item.animation.secondaryPosition;
        screen.x = static_cast<float>(item.position.x + 128.0 + 192.0);
        screen.y = static_cast<float>(item.position.y + 16.0);
        screen.z = item.position.z;
        item.topMarker.secondaryPosition = screen;
        if (screen.y < 8.0f) {
            const float distance = static_cast<float>(item.topMarker.secondaryPosition.y - 8.0);
            item.topMarker.secondaryPosition.y = 24.0f;
            unsigned char &alpha = reinterpret_cast<unsigned char *>(&item.topMarker.color)[3];
            if (distance >= 32.0f)
                alpha = 255;
            else
                alpha = static_cast<unsigned char>(static_cast<int>(distance * 0.03125 * 255.0));
            item.topMarker.Draw(g_AnmManager);
            item.drewTopMarker = 1;
        } else {
            item.animation.Draw(g_AnmManager);
            item.drewTopMarker = 0;
        }
    }
    return 1;
}
