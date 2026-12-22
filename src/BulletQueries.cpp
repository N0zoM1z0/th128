#include "AngleMath.hpp"
#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "BulletFrame.hpp"
#include "BulletHelpers.hpp"
#include "EnemyDeath.hpp"
#include "EngineWave1B.hpp"

extern const unsigned int g_BulletBurstSmallColors[];    // 0x004B4C50
extern const unsigned int g_BulletBurstMediumColors[];   // 0x004B4C90
extern const unsigned int g_BulletBurstLargeColors[];    // 0x004B4CB0

namespace th128 {
namespace {
struct BulletQueryManager
{
    unsigned char unknown00[0x14];
    BulletFrameOwner *layers[12];                // +0x14
    ZunVec3 queryOrigin;                         // +0x44
    ZunVec3 querySize;                           // +0x50
    unsigned char unknown5C[0x64 - 0x5C];
    BulletFrameOwner bullets[0x7D0];             // +0x64
    unsigned char unknownAfter[0x8A7F9C - 0x64 - 0x7D0 * 0x11B8];
    EnemyWorldAnimationResource *resource;       // +0x8A7F9C
};

// The frame owner leaves this list link unnamed.
__forceinline BulletFrameOwner *&QueryNext(BulletFrameOwner *bullet)
{
    return *reinterpret_cast<BulletFrameOwner **>(
        reinterpret_cast<unsigned char *>(bullet) + 0x11B4);
}

__forceinline void SetBulletScale(AnmVm *vm, float x, float y)
{
    vm->flags |= 8;
    vm->scale2X = x;
    vm->scale2Y = y;
}

__forceinline void DrawBulletVm(BulletFrameOwner *bullet, AnmVm *vm)
{
    vm->secondaryPosition.x = (float)(bullet->position.x + 128.0 + 192.0);
    vm->secondaryPosition.y = (float)(bullet->position.y + 16.0);
    vm->secondaryPosition.z = bullet->position.z;
    if ((vm->flags & 0x40000000u) != 0) {
        vm->unknown02C = AddAngles(bullet->heading, 1.5707964f);
        vm->flags |= 4;
    }
    if ((bullet->flags & 0x40) != 0) {
        SetBulletScale(vm, bullet->scale, bullet->scale);
    }
    vm->Draw(g_AnmManager);
}
}

__forceinline void TintBulletBurst(BulletFrameOwner *bullet, AnmVm *burst)
{
    const AnmFileEntry *const sprite = bullet->animation.anmFileEntry;
    if (sprite != 0) {
        const int color = *reinterpret_cast<const short *>(
            reinterpret_cast<const unsigned char *>(bullet) + 0x11B2);
        if (!(16.0f < sprite->spriteWidth))
            burst->color = g_BulletBurstSmallColors[color];
        else if (!(32.0f < sprite->spriteWidth))
            burst->color = g_BulletBurstMediumColors[color];
        else
            burst->color = g_BulletBurstLargeColors[color];
    }
}

// 0x00409010: draw one of the manager's bullet layers.
int __stdcall DrawBulletLayer(void *object, int layer)
{
    BulletQueryManager *const manager = reinterpret_cast<BulletQueryManager *>(object);
    for (BulletFrameOwner *bullet = manager->layers[layer]; bullet != 0;
         bullet = bullet->nextInLayer) {
        if ((bullet->shadow.flags & 1) != 0)
            DrawBulletVm(bullet, &bullet->shadow);
        DrawBulletVm(bullet, &bullet->animation);
    }
    return 1;
}

// 0x0040C040: chain the on-screen bullets that touch a rotated rectangle.
BulletFrameOwner *__stdcall CollectBulletsInRect(void *object, const ZunVec3 *origin,
    const ZunVec3 *size, float angle)
{
    BulletQueryManager *const manager = reinterpret_cast<BulletQueryManager *>(object);
    BulletFrameOwner *head = 0;
    BulletFrameOwner *tail = 0;
    manager->queryOrigin = *origin;
    manager->querySize = *size;
    BulletFrameOwner *bullet = manager->bullets;
    int remaining = 0x7D0;
    do {
        if (bullet->state != 2 && bullet->state != 1)
            continue;
        if ((bullet->flags & 0x20) != 0)
            continue;
        const float radius = bullet->scale * bullet->hitbox.x;
        if (Ew1bCircleIntersectsRotatedRect(origin->x, origin->y, size->x, size->y, angle,
                bullet->position.x, bullet->position.y, radius) == 0)
            continue;
        if (Ew1bCircleIntersectsRotatedRect(0.0f, 224.0f, 384.0f, 448.0f, 0.0f,
                bullet->position.x, bullet->position.y, radius) == 0)
            continue;
        if (head == 0)
            head = bullet;
        else
            QueryNext(tail) = bullet;
        bullet->animation.stateFlags &= ~0xC0u;
        QueryNext(bullet) = 0;
        tail = bullet;
    } while (++bullet, --remaining != 0);
    return head;
}

// 0x0040C830: burst every live bullet inside the last queried rectangle.
int __stdcall CancelBulletsInQueryRect(void *object)
{
    BulletQueryManager *const manager = reinterpret_cast<BulletQueryManager *>(object);
    const float halfWidth = (float)(manager->querySize.x * 0.5);
    const float halfHeight = (float)(manager->querySize.y * 0.5);
    const float left = manager->queryOrigin.x - halfWidth;
    const float top = manager->queryOrigin.y - halfHeight;
    const float right = manager->queryOrigin.x + halfWidth;
    const float bottom = manager->queryOrigin.y + halfHeight;
    BulletFrameOwner *bullet = manager->bullets;
    int remaining = 0x7D0;
    do {
        if (bullet->state == 0 || bullet->state == 3)
            continue;
        if ((bullet->flags & 0x20) != 0 || bullet->cooldown != 0)
            continue;
        const float boxWidth = (float)(bullet->hitbox.x * 0.5);
        const float boxLeft = bullet->position.x - boxWidth;
        const float boxHeight = (float)(bullet->hitbox.y * 0.5);
        const float boxTop = bullet->position.y - boxHeight;
        const float boxRight = bullet->position.x + boxWidth;
        const float boxBottom = bullet->position.y + boxHeight;
        if (boxRight <= left || boxLeft > right || boxBottom <= top || boxTop > bottom)
            continue;
        reinterpret_cast<BulletItemMini *>(bullet)->ResetTimersAndClearFlag0();
        const AnmId id = manager->resource->Create(23, 100,
            reinterpret_cast<const CoreFloat3 *>(&bullet->position));
        TintBulletBurst(bullet, g_AnmManager->GetVmById(id));
        *reinterpret_cast<BulletFrameOwner **>(
            reinterpret_cast<unsigned char *>(bullet) + 0x11B4) = 0;
    } while (++bullet, --remaining != 0);
    return 0;
}

// 0x0040CB90: score the live bullets around a point; closer and larger bullets
// count for more.
int __stdcall WeighBulletsNear(void *object, const ZunVec3 *point, float radius)
{
    BulletQueryManager *const manager = reinterpret_cast<BulletQueryManager *>(object);
    BulletFrameOwner *bullet = manager->bullets;
    int total = 0;
    int remaining = 0x7D0;
    do {
        if (bullet->state == 0 || bullet->state == 3)
            continue;
        const float distance =
            (bullet->position.x - point->x) * (bullet->position.x - point->x) +
            (bullet->position.y - point->y) * (bullet->position.y - point->y);
        const float reach = bullet->hitbox.x + radius;
        if (!(distance < reach * reach))
            continue;
        const AnmFileEntry *const sprite = bullet->animation.anmFileEntry;
        int weight;
        if (8.0f >= sprite->spriteWidth)
            weight = 1;
        else if (16.0f >= sprite->spriteWidth)
            weight = 1;
        else {
            weight = 2;
            if (32.0f < sprite->spriteWidth)
                weight = 4;
        }
        if ((bullet->hitbox.x + 2.0) * (bullet->hitbox.x + 2.0) > distance)
            weight *= 4;
        else if ((bullet->hitbox.x + 4.0) * (bullet->hitbox.x + 4.0) > distance)
            weight *= 3;
        else if ((bullet->hitbox.x + 8.0) * (bullet->hitbox.x + 8.0) > distance)
            weight *= 2;
        total += weight;
    } while (++bullet, --remaining != 0);
    return total;
}
}
