#include "EnemyDeath.hpp"
#include "CardActivityViews.hpp"
#include "EffectBitmapHelpers.hpp"
#include "SoundManager.hpp"

namespace th128 {
struct EnemyItemVelocity {
    float x, y;
    void FromAngle(float angle, float speed);
};
struct EnemyDroppedItem {
    AnmVm animation, shadow;                       // +000, +4E8
    unsigned int flags;                           // +9D0
    ZunVec3 position;                             // +9D4
    EnemyItemVelocity velocity;                   // +9E0
    float velocityZ, motionExtra;                 // +9E8
    ZunTimer age;                                 // +9F0
    unsigned char unknownA04[0x14];
    int state, kind, collectionKind;              // +A18
    float effectProgress;                         // +A24
    int specialValue;                             // +A28
    unsigned char unknownA2C[0x14];
};
struct EnemyItemManager {
    unsigned char unknown000[0x14];
    EnemyDroppedItem ordinary[600];               // +000014
    unsigned char unknown180614[0x18AA14 - 0x180614];
    EnemyDroppedItem special[100];                // +18AA14
    int unknown1CAB14, specialCursor, specialCount;
};
typedef char EnemyItemSize[(sizeof(EnemyDroppedItem) == 0xA40) ? 1 : -1];
typedef char EnemyItemPositionOffset[(offsetof(EnemyDroppedItem, position) == 0x9D4) ? 1 : -1];
typedef char EnemyItemStateOffset[(offsetof(EnemyDroppedItem, state) == 0xA18) ? 1 : -1];
typedef char EnemyItemSpecialOffset[(offsetof(EnemyItemManager, special) == 0x18AA14) ? 1 : -1];
typedef char EnemyItemCursorOffset[(offsetof(EnemyItemManager, specialCursor) == 0x1CAB18) ? 1 : -1];

EnemyDroppedItem *EnemyDropPosition::CreateItem(int kind, float angle, float speed) const {
    EnemyItemManager *manager = reinterpret_cast<EnemyItemManager *>(g_EffItemMgr);
    if (kind == 9) {
        int cursor = manager->specialCursor;
        EnemyDroppedItem *item = &manager->special[cursor];
        ++manager->specialCount;
        if (item->state == 0) {
            int value;
            if (manager->specialCount >= 1024) value = cursor % 32 + 16;
            else if (manager->specialCount >= 512) value = cursor % 16 + 8;
            else if (manager->specialCount >= 256) value = cursor % 8 + 4;
            else value = cursor % 4;
            item->specialValue = value;
            item->state = 5;
            item->kind = 9;
            item->collectionKind = 9;
            item->position = *reinterpret_cast<const ZunVec3 *>(this);
            item->velocity.FromAngle(angle, speed);
            item->velocityZ = 0.0f;
            item->age.Initialize();
            item->age.currentF = 0.0f;
            item->age.current = 0;
            item->age.previous = -1;
            item->motionExtra = 0.0f;
            item->flags = 0;
        }
        manager->specialCursor = (manager->specialCursor + 1) % 100;
        return item;
    }
    EnemyDroppedItem *item = manager->ordinary;
    if (kind == 1) kind = 2;
    for (int index = 0; index < 600; ++index, ++item) {
        if (item->state == 0)
            goto initializeOrdinary;
    }
    // Exhaustion returns the one-past slot without initializing it.
    return item;
initializeOrdinary:
    item->state = 1;
    item->position = *reinterpret_cast<const ZunVec3 *>(this);
    if (item->position.x <= -192.0f) item->position.x = -192.0f;
    else if (item->position.x >= 192.0f) item->position.x = 192.0f;
    item->velocity.FromAngle(angle, speed);
    item->velocityZ = 0.0f;
    item->age.Initialize();
    item->age.currentF = 0.0f;
    item->age.current = 0;
    item->age.previous = -1;
    item->motionExtra = 0.0f;
    item->effectProgress = 0.0f;
    item->flags = 0;
    if (kind == 4) item->state = 3;
    if (kind == 4 || kind == 5 || kind == 6 || kind == 7) {
        reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource)->Create(
            23, 104, reinterpret_cast<const CoreFloat3 *>(&item->position));
        g_SoundManager.PlaySfx(0x32);
    }
    item->kind = kind;
    item->collectionKind = 0;
    AnmResource *resource = g_CardEffectResources->resource;
    item->animation.ResetForReuse();
    *reinterpret_cast<unsigned short *>(item->animation.unknown4CC + 4) = 0x1010;
    resource->BindVmScript(&item->animation, kind + 232);
    resource = g_CardEffectResources->resource;
    item->shadow.ResetForReuse();
    *reinterpret_cast<unsigned short *>(item->shadow.unknown4CC + 4) = 0x1010;
    resource->BindVmScript(&item->shadow, kind + 252);
    item->animation.color = 0xFFFFFFFFu;
    return item;
}
}
