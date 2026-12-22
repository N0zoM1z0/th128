#include "AngleMath.hpp"
#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmVm.hpp"
#include "BulletFrame.hpp"
#include "EngineWave1B.hpp"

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
}
