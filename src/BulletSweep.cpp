#include "AnmManager.hpp"
#include "BulletLaunchViews.hpp"
#include "BulletPoolFrame.hpp"
#include "EnemyDeath.hpp"
#include "ZeroCallMedium11.hpp"

namespace th128 {
namespace {
__forceinline void StopCancelAnimation(AnmVm &vm)
{
    if (vm.stopCallback != 0)
        vm.stopCallback(&vm, 1);
    vm.currentFrame = 1;
}

__forceinline AnmVm *ResolveCancelEffect(AnmId &&id)
{
    AnmVm *effect = g_AnmManager->GetVmById(id);
    if (effect == 0)
        id.id = 0;
    return effect;
}
} // namespace

// The player and dialogue callers clear the same enemy-bullet pool.
void CancelPlayerBullets()
{
    BulletPoolFrame *pool = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
    const unsigned int callbackOffset = offsetof(BulletFrameOwner, animation) +
        offsetof(AnmVm, stopCallback);
    // This cursor addresses the primary VM callback; the last pool entry is not swept.
    unsigned char *const callbacks = reinterpret_cast<unsigned char *>(&pool->entries) + callbackOffset;
    for (int i = 0; i < 2000; ++i) {
        unsigned char *callback = callbacks + i * sizeof(BulletFrameOwner);
        BulletFrameOwner &bullet = *reinterpret_cast<BulletFrameOwner *>(callback - callbackOffset);
        const unsigned short state = bullet.state;
        if (state == 0 || state == 3) continue;
        if (state != 2 && state != 1) continue;
        bullet.state = 3;
        StopCancelAnimation(bullet.animation);
        if (bullet.shadow.flags & 1U)
            StopCancelAnimation(bullet.shadow);

        const int script = bullet.cancelScript;
        if (script >= 0) {
            BulletPoolFrame *active = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager);
            EnemyWorldAnimationResource &resource = *reinterpret_cast<EnemyWorldAnimationResource *>(active->resource);
            const CoreFloat3 &position = *reinterpret_cast<const CoreFloat3 *>(&bullet.position);
            AnmVm *effect = ResolveCancelEffect(resource.Create(23, script, &position));
            const Zc11Float3 step = {
                bullet.velocity.x * g_TimeScale, g_TimeScale * bullet.velocity.y, g_TimeScale * bullet.velocity.z
            };
            const Zc11Float3 movement = {
                (float)(step.x * 10.0), (float)(step.y * 10.0), (float)(step.z * 10.0)
            };
            Zc11InitBulletTimer(reinterpret_cast<Zc11BulletObj *>(effect), 30, 6, &g_Zc11CamPos, &movement);
        }
        bullet.age.Initialize();
        bullet.age.current = 0;
        bullet.age.currentF = 0.0f;
        bullet.age.previous = -1;
    }
}
} // namespace th128
