#pragma once
#include "EnemyFrame.hpp"
#include "AnmResource.hpp"

// Physical provider views from JP v1.00a. Original class/TU names are provisional.

namespace th128 {
struct EnemyWorldAnimationResource {
    unsigned char unknown000[0x130];
    int activeVmCount;
    AnmId Create(int state, int script, const CoreFloat3 *position);
};
struct EnemyDroppedItem;
struct EnemyDropPosition {
    float x, y, z;
    EnemyDropPosition() {}
    void SetEllipseOffset(float angle, float radiusX, float radiusY);
    EnemyDroppedItem *CreateItem(int kind, float angle, float speed) const;
    void Emit(DropArea *area) const;
};
void EmitAllEnemyDrops(DropArea *area, const EnemyDropPosition *position);
}
