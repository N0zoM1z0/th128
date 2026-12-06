#include "OpusWave20.hpp"
#include "AnmResource.hpp"
#include "BulletLaunchViews.hpp"
#include "GuiLaserWave.hpp"
#include "SoundManager.hpp"
#include "ZeroCallBatchA.hpp"

namespace th128 {
namespace {
struct LaserResourceView
{
    unsigned char unknown00[0x5F4];
    AnmResource *resource;
};

__forceinline AnmResource *LaserAnimationResource()
{
    return reinterpret_cast<const LaserResourceView *>(g_GlwLaserMgr)->resource;
}

__forceinline void StopLaunchVm(AnmVm &vm)
{
    if (vm.stopCallback != 0)
        vm.stopCallback(&vm, 2);
    vm.currentFrame = 2;
    vm.Update();
    vm.flags = (vm.flags & ~0xC0U) | 0x20U;
}

__forceinline void PrepareMainLaunchVm(AnmVm &vm, LfbLaserBase *laser)
{
    vm.ResetForReuse();
    vm.anmFileResolver = reinterpret_cast<int (__fastcall *)(AnmVm *, int)>(ZcaGetBulletParam32);
    vm.unknown4E4 = reinterpret_cast<unsigned int>(laser);
    BindPreparedBulletAnimation(LaserAnimationResource(),
        g_BulletLaunchTypes[laser->vmType5B8].mainScript, &vm);
    StopLaunchVm(vm);
}

__forceinline void BindSecondaryLaunchVm(AnmVm &vm, AnmResource *resource, int scriptIndex)
{
    vm.ResetForReuse();
    *reinterpret_cast<unsigned short *>(vm.unknown4CC + 4) = 0x1010;
    resource->BindVmScript(&vm, scriptIndex);
}

__forceinline void OffsetLaunchPosition(ZunVec3 &position, float angle, float distance)
{
    if (distance != 0.0f)
    {
        ZunVec3 offset;
        offset.SetPolarXY(angle, distance);
        position.x += offset.x;
        position.y += offset.y;
    }
}
}

int Ow20LaserThreeVm::Slot03(const void *packet)
{
    memcpy(&state, packet, sizeof(state));
    const EnemyLaserLinePacket &shot = *reinterpret_cast<const EnemyLaserLinePacket *>(&state);
    state0C = 2;
    type10 = 0;
    vmType5B8 = shot.type;
    vmColor5BC = shot.color;

    AnmVm &main = reinterpret_cast<AnmVm &>(vm0);
    AnmVm &secondary = reinterpret_cast<AnmVm &>(vm1);
    AnmVm &end = reinterpret_cast<AnmVm &>(vm2);
    PrepareMainLaunchVm(main, this);
    AnmResource *resource = LaserAnimationResource();
    const int color = shot.color;
    main.flags = (main.flags & 0xE18FFFFFU) | 0x01800000U;
    BindSecondaryLaunchVm(secondary, resource, color + 0x38);
    StopLaunchVm(secondary);
    secondary.flags = (secondary.flags & 0xE1FFFFFFU) | 0x01000000U;
    BindSecondaryLaunchVm(end, LaserAnimationResource(), shot.color + 0xDD);

    timer5a0.SetInt(30);
    if (shot.sound >= 0)
        g_SoundManager.PlaySfxWithPan(shot.sound, 0.0f);
    timer28.ResetToMinusOne();
    timer3c.ResetToMinusOne();

    LfbLaserSub &motion = subs[0];
    memcpy(&motion.position, &shot.start, sizeof(motion.position));
    OffsetLaunchPosition(motion.position, shot.angle, shot.distance);
    motion.length = shot.shooterX;
    motion.width = shot.value340;
    motion.speed = shot.speed;
    motion.angle = shot.angle;
    const float initialGrowth = shot.shooterY < motion.length ? 0.01f : 0.0f;
    memcpy(motion.unknown28, &initialGrowth, sizeof(initialGrowth));
    motion.velocity.SetPolarXY(motion.angle, motion.speed);
    return 0;
}

int Ow20LaserInfinite::Slot03(const void *packet)
{
    memcpy(&state, packet, sizeof(state));
    const EnemyLaserInfinitePacket &shot = *reinterpret_cast<const EnemyLaserInfinitePacket *>(&state);
    state0C = 3;
    type10 = 1;
    vmType5B8 = shot.type;
    vmColor5BC = shot.color;

    AnmVm &main = reinterpret_cast<AnmVm &>(vm0);
    AnmVm &secondary = reinterpret_cast<AnmVm &>(vm1);
    PrepareMainLaunchVm(main, this);
    AnmResource *resource = LaserAnimationResource();
    const int color = shot.color;
    main.flags = (main.flags & 0xE18FFFFFU) | 0x01800000U;
    BindSecondaryLaunchVm(secondary, resource, color + 0x38);
    StopLaunchVm(secondary);
    const int sound = shot.sound;
    secondary.flags = (secondary.flags & 0xE1FFFFFFU) | 0x01000000U;
    if (sound >= 0)
        g_SoundManager.PlaySfxWithPan(sound, 0.0f);

    LfbLaserSub &motion = subs[0];
    memcpy(&motion.position, &shot.start, sizeof(motion.position));
    if (shot.distance != 0.0f)
    {
        ZunVec3 offset;
        offset.SetPolarXY(shot.angle, shot.distance);
        motion.position.x += offset.x;
        motion.position.y += offset.y;
    }
    motion.length = shot.shooterX;
    motion.id = shot.id;
    motion.width = 2.0f;
    unknown934 = 0;
    motion.speed = shot.speed;
    motion.angle = shot.angle;
    return 0;
}

} // namespace th128
