#include "OpusWave02.hpp"
#include "BulletLaunchViews.hpp"
#include "ZeroCallBatchA.hpp"

namespace th128 {

// 0x0040A990: change a live bullet to the proximity-cancel type and rebind its VMs.
void Ow2CancelBullet(Ow2Bullet *entry)
{
    BulletFrameOwner &bullet = *reinterpret_cast<BulletFrameOwner *>(entry);
    BulletLaunchIdentity &identity = *reinterpret_cast<BulletLaunchIdentity *>(bullet.unknown11AC);
    BulletLaunchType &cancel = g_BulletLaunchTypes[25];
    identity.type = 25;
    identity.color = 0;
    const float radius = cancel.hitboxRadius;
    bullet.hitbox.y = radius;
    bullet.hitbox.x = radius;
    identity.info = &cancel;
    *reinterpret_cast<float *>(bullet.unknownA00) = cancel.shapeScale;
    bullet.layer = cancel.layer;

    bullet.animation.ResetForReuse();
    bullet.animation.anmFileResolver = reinterpret_cast<int (__fastcall *)(AnmVm *, int)>(&ZcaGetBulletParam16);
    bullet.animation.unknown4E4 = reinterpret_cast<unsigned int>(&bullet);
    BindPreparedBulletAnimation(reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource,
        cancel.mainScript, &bullet.animation);
    bullet.flags |= 0x10U;

    bullet.shadow.ResetForReuse();
    bullet.shadow.flags &= ~1U;
    if (cancel.shadowScript != 0)
    {
        bullet.shadow.flags |= 1U;
        BindPreparedBulletAnimation(reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource,
            cancel.shadowScript, &bullet.shadow);
    }

    switch (cancel.spriteMode)
    {
    case 0:
        bullet.cancelScript = identity.color * 2 + 4;
        return;
    case 1:
        bullet.cancelScript = g_BulletLaunchSpriteByColor[identity.color];
        return;
    case 2:
        bullet.cancelScript = -1;
        bullet.flags |= 0x10U;
        return;
    case 3:
        bullet.cancelScript = 16;
        return;
    case 4:
        bullet.cancelScript = 6;
        return;
    case 5:
        bullet.cancelScript = 12;
        return;
    case 6:
        const int sprite = g_BulletLaunchTypes[identity.type].colorSprites[identity.color * 4];
        bullet.flags |= 0x10U;
        bullet.cancelScript = sprite;
        return;
    }
}

} // namespace th128
