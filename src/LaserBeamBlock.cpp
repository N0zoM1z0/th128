#include "LaserBeamBlock.hpp"

#include <math.h>

namespace th128 {
struct BeamBlockObject {
    unsigned char unknown00[0x10];
    ZunVec3 position;                           // +0x10
    float size;                                 // +0x1C
    unsigned char unknown20[0x24 - 0x20];
    int age;                                    // +0x24
    unsigned char unknown28[0x38 - 0x28];
    int delay;                                  // +0x38
};
struct BeamBlockEnemy {
    unsigned char unknown0000[0x11FC];
    ZunVec3 position;                           // +0x11FC
    unsigned char unknown1208[0x12A0 - 0x1208];
    float size;                                 // +0x12A0
    unsigned char unknown12A4[0x50AC - 0x12A4];
    unsigned int flags;                         // +0x50AC, 0x1000 blocks beams
};
struct BeamObjectNode {
    BeamBlockObject *object;
    BeamObjectNode *next;
};
struct BeamEnemyNode {
    BeamBlockEnemy *enemy;
    BeamEnemyNode *next;
};
struct BeamObjectOwner {
    unsigned char unknown00000[0x65A14];
    BeamObjectNode *head;                       // +0x65A14
};
struct BeamEnemyOwner {
    unsigned char unknown00[0xB8];
    BeamEnemyNode *head;                        // +0xB8
};
} // namespace th128

extern th128::BeamObjectOwner *g_BeamObjectOwner;   // 0x004B8938
extern th128::BeamEnemyOwner *g_BeamEnemyOwner;     // 0x004B8948

namespace th128 {
namespace {
inline float BeamLocalLengthSquared(const ZunVec3 &point)
{
    return point.x * point.x + point.y * point.y;
}
} // namespace

// 0x0040FD00
float __stdcall LaserBeamObjectLimit(const ZunVec3 *origin, float angle)
{
    float limit = 99999.0f;
    BeamObjectNode *next;
    for (BeamObjectNode *node = g_BeamObjectOwner->head; node != 0; node = next) {
        next = node->next;
        const BeamBlockObject *const object = node->object;
        if (object->delay > 0 || object->age <= 5)
            continue;
        const float radius = object->size * 0.65f;
        const float dx = object->position.x - origin->x;
        const float dy = object->position.y - origin->y;
        const float negative = -angle;
        const float sine = sinf(negative);
        const float cosine = cosf(negative);
        ZunVec3 local;
        local.x = cosine * dx - sine * dy;
        local.y = sine * dx + cosine * dy;
        if (fabsf(local.y) > radius)
            continue;
        if (local.x < -radius)
            continue;
        if (local.x < 0.0f) {
            const float distance = BeamLocalLengthSquared(local);
            if (distance > radius * radius)
                continue;
        }
        const float ratio = local.y / radius;
        const float halfChord = sqrtf(1.0f - ratio * ratio) * radius;
        const float entry = local.x - halfChord;
        if (entry < limit) {
            limit = entry;
            if (entry <= 0.0f)
                return 0.0f;
        }
    }
    return limit;
}

// 0x0041E290
float __stdcall LaserBeamEnemyLimit(const ZunVec3 *origin, float angle)
{
    float limit = 9999.0f;
    BeamEnemyNode *next;
    for (BeamEnemyNode *node = g_BeamEnemyOwner->head; node != 0; node = next) {
        next = node->next;
        const BeamBlockEnemy *const enemy = node->enemy;
        if ((enemy->flags & 0x1000) == 0)
            continue;
        const float radius = enemy->size * 0.5f;
        const float dx = enemy->position.x - origin->x;
        const float dy = enemy->position.y - origin->y;
        const float negative = -angle;
        const float sine = sinf(negative);
        const float cosine = cosf(negative);
        ZunVec3 local;
        local.x = cosine * dx - sine * dy;
        local.y = sine * dx + cosine * dy;
        if (fabsf(local.y) > radius)
            continue;
        if (local.x < -radius)
            continue;
        if (local.x < 0.0f) {
            const float distance = BeamLocalLengthSquared(local);
            if (distance > radius * radius)
                continue;
        }
        const float ratio = local.y / radius;
        const float halfChord = sqrtf(1.0f - ratio * ratio) * radius;
        const float entry = local.x - halfChord;
        if (entry < limit) {
            limit = entry;
            if (entry <= 0.0f)
                return 0.0f;
        }
    }
    return limit;
}
} // namespace th128
