#include "BulletCancel.hpp"
#include "AnmManager.hpp"
#include "BulletLaunchViews.hpp"
#include "CoreMathHelpers.hpp"
#include "EnemyDeath.hpp"
#include "EngineWave1B.hpp"

#include <string.h>

namespace th128 {

namespace {
__forceinline void ApplyBulletCancel(BulletFrameOwner *bullet)
{
    ZunVec3 &position = bullet->position;
    if (bullet->animation.stopCallback != 0)
        bullet->animation.stopCallback(&bullet->animation, 1);
    bullet->animation.currentFrame = 1;
    if (bullet->shadow.flags & 1U)
    {
        if (bullet->shadow.stopCallback != 0)
            bullet->shadow.stopCallback(&bullet->shadow, 1);
        bullet->shadow.currentFrame = 1;
    }

    if (bullet->cancelScript >= 0)
    {
        BulletPoolFrame *active = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
        AnmId id = reinterpret_cast<EnemyWorldAnimationResource *>(active->resource)->Create(
            23, bullet->cancelScript, reinterpret_cast<const CoreFloat3 *>(&position));
        if (g_AnmManager->GetVmById(id) == 0)
            id.id = 0;
    }

    const CoreFloat3 step = {
        bullet->velocity.x * g_TimeScale,
        g_TimeScale * bullet->velocity.y,
        g_TimeScale * bullet->velocity.z
    };
    const CoreFloat3 drift = {
        (float)(step.x * 0.5),
        (float)(step.y * 0.5),
        (float)(0.5 * step.z)
    };
    position.x += drift.x;
    position.y += drift.y;
    position.z += drift.z;
    bullet->state = 4;
    bullet->age.Initialize();
    bullet->age.current = 0;
    bullet->age.currentF = 0.0f;
    bullet->age.previous = -1;
}

template<bool CheckCooldown>
__forceinline int CancelBulletsInCircle(const CoreFloat3 *center, float radius)
{
    BulletPoolFrame *manager = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
    BulletFrameOwner *bullet = manager->entries;
    for (int remaining = 2000; remaining != 0; ++bullet, --remaining)
    {
        if (bullet->state != 2 && bullet->state != 1)
            continue;
        if (CheckCooldown && bullet->cooldown != 0)
            continue;
        const float dx = bullet->position.x - center->x;
        const float dy = bullet->position.y - center->y;
        const float expanded = (float)(bullet->hitbox.x * 0.5 + radius);
        const float distanceSquared = dx * dx + dy * dy;
        if (distanceSquared > expanded * expanded)
            continue;
        ApplyBulletCancel(bullet);
    }
    return 0;
}
}

// 0x0040C190; state check only.
__declspec(noinline) int __stdcall CancelEnemyBulletsInCircle(const CoreFloat3 *center, float radius)
{
    return CancelBulletsInCircle<false>(center, radius);
}

// 0x0040C3A0; same circle test, with the cooldown gate.
__declspec(noinline) int __stdcall CancelEnemyBulletsInCirclePeer(const CoreFloat3 *center, float radius)
{
    return CancelBulletsInCircle<true>(center, radius);
}

// 0x0040C5B0; src/EnemyExtension.cpp's 0x264 is the sole reviewed caller.
__declspec(noinline) int __stdcall CancelEnemyBulletsInRotatedBox(
    const CoreFloat3 *center, const CoreFloat3 *size, float angle)
{
    BulletPoolFrame *manager = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
    memcpy(manager->unknown044, center, sizeof(*center));
    memcpy(manager->unknown044 + sizeof(*center), size, sizeof(*size));

    BulletFrameOwner *bullet = manager->entries;
    for (int left = 2000; left > 0; --left, ++bullet)
    {
        if (bullet->state != 2 && bullet->state != 1)
            continue;
        if (bullet->cooldown != 0)
            continue;
        const float radius = bullet->scale * bullet->hitbox.x;
        ZunVec3 &position = bullet->position;
        if (!Ew1bCircleIntersectsRotatedRect(center->x, center->y, size->x, size->y,
                angle, position.x, position.y, radius))
            continue;
        if (!Ew1bCircleIntersectsRotatedRect(0.0f, 224.0f, 384.0f, 448.0f, 0.0f,
                position.x, position.y, radius))
            continue;

        ApplyBulletCancel(bullet);
    }
    return 0;
}

} // namespace th128
