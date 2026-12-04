#include "OpusWave20.hpp"
#include "AnmResource.hpp"
#include "EnemyFrame.hpp"
#include "Laser.hpp"
#include "LaserMotherHelpers.hpp"
#include "PlayerGraze.hpp"

namespace th128 {
namespace {
// The original slot-8 signature is more specific than the five-int slot
// in the provisional LaserDataInf declaration.
struct LineCollisionSlots
{
    void *unknown00[8];
    int (__thiscall *cancelBox)(Ow20LaserThreeVm *, const ZunVec3 *, const ZunVec3 *, float, int, int);
};

inline const LineCollisionSlots *CollisionSlots(const Ow20LaserThreeVm *laser)
{
    return *reinterpret_cast<const LineCollisionSlots *const *>(laser);
}

inline void SetLineScale(float &component, unsigned int &flags, const float &value, const float &divisor)
{
    const double ratio = (double)value / divisor;
    flags |= 8;
    component = (float)ratio;
}

inline LmVec3 &PlayfieldPoint(ZunVec3 &point)
{
    return reinterpret_cast<LmVec3 &>(point);
}
}

// 0x0042BB10: drain EX effects, grow or move the segment, then update its VMs.
int Ow20LaserThreeVm::Slot04()
{
    unsigned int &active = *reinterpret_cast<unsigned int *>(pad598);
    // Only the original virtual slot order is shared with this view.
    LaserDataInf &dispatch = reinterpret_cast<LaserDataInf &>(*this);
    int rescan;
    do
    {
        dispatch.Slot01();
        if (active == 0)
            break;
        rescan = 0;
        if (active & 1U) rescan = dispatch.Slot13();
        if (active & 4U) rescan += dispatch.Slot14();
        if (active & 8U) rescan += dispatch.Slot15();
        if (active & 0x10U)
        {
            switch (*reinterpret_cast<const int *>(subs[4].unknown28 + 4))
            {
            case 0: rescan += dispatch.Slot16(); break;
            case 1: rescan += dispatch.Slot17(); break;
            case 2: rescan += dispatch.Slot18(); break;
            }
        }
        if (active & 0x40U) rescan += dispatch.Slot19();
        if (active & 0x1000U) rescan += dispatch.Slot20();
        if (active & 0x80000000U)
        {
            LfbTimer &delay = subs[5].timer;
            if (delay.cur <= 0)
            {
                active ^= 0x80000000U;
                ++rescan;
            }
            else
            {
                delay.prev = delay.cur;
                if (*delay.scale > (double)0.99f && *delay.scale < 1.01f)
                    delay.curF = (float)(delay.curF - 1.0);
                else
                {
                    const float delta = (float)(*delay.scale * 1.0);
                    delay.curF -= delta;
                }
                delay.cur = (int)delay.curF;
            }
        }
        if (f5b4 != 0)
            --f5b4;
    } while (rescan != 0);

    LfbLaserSub &motion = subs[0];
    EnemyLaserLinePacket &shot = reinterpret_cast<EnemyLaserLinePacket &>(state);
    float &travel = *reinterpret_cast<float *>(motion.unknown28);
    // Bounds and collision only observe XY. SetPolarXY leaves Z alone.
    ZunVec3 point;
    if (motion.length < shot.shooterY)
    {
        point.z = 0.0f;
        const float nextLength = motion.length + motion.speed * g_LfbTimeScale;
        motion.length = nextLength;
        if (shot.shooterY < nextLength)
            motion.length = shot.shooterY;
    }
    else
    {
        travel += motion.speed * g_LfbTimeScale;
        point.x = motion.velocity.x * g_LfbTimeScale;
        point.y = motion.velocity.y * g_LfbTimeScale;
        point.z = motion.velocity.z * g_LfbTimeScale;
        motion.position += point;
        if (shot.shooterZ > 0.0f && shot.shooterZ < (double)motion.length + travel)
        {
            const float remaining = shot.shooterZ - travel;
            motion.length = remaining;
            shot.shooterY = remaining;
            if (remaining <= 0.0f)
                return 1;
        }
    }

    if (timer5a0.cur <= 0)
    {
        point.SetPolarXY(motion.angle, motion.length);
        point += motion.position;
        if (PlayfieldPoint(motion.position).IsOutsidePlayfield(motion.width, motion.width) &&
            PlayfieldPoint(point).IsOutsidePlayfield(motion.width, motion.width))
            return 1;
    }
    else
    {
        reinterpret_cast<ZunTimer &>(timer5a0).Add(-1.0f);
    }

    if (motion.length > 16.0f && motion.width > 3.0f)
    {
        point.SetPolarXY(motion.angle, (float)(motion.length / 10.0));
        point += motion.position;
        const float hitWidth = (float)(motion.width < 32.0f
            ? motion.width * 0.5 : motion.width - (16.0 + motion.width) * 0.5);
        const float hitLength = (float)((motion.length * 4.0) / 5.0);
        const int collision = g_EnemyFramePlayer->CollideBox(
            reinterpret_cast<const CoreFloat3 *>(&point), motion.angle, hitWidth, hitLength);
        if (collision == 1)
        {
            const ZunVec3 extent = {32.0f, 32.0f, 0.0f};
            CollisionSlots(this)->cancelBox(this, &g_EnemyFramePlayer->position, &extent, 0.0f, 0, 1);
        }
        else if (collision == 2)
        {
            if (timer28.cur % 3 == 0)
                RegisterPlayerGraze(reinterpret_cast<const CoreFloat3 *>(&g_EnemyFramePlayer->position));
            reinterpret_cast<ZunTimer &>(timer28).Increment();
        }
    }

    AnmVm &main = reinterpret_cast<AnmVm &>(vm0);
    SetLineScale(main.scaleX, main.flags, motion.width, main.anmFileEntry->spriteWidth);
    SetLineScale(main.scaleY, main.flags, motion.length, main.anmFileEntry->spriteHeight);
    main.Update();
    if (travel == 0.0f)
        reinterpret_cast<AnmVm &>(vm1).Update();
    reinterpret_cast<AnmVm &>(vm2).Update();

    timer3c.prev = timer3c.cur;
    if (*timer3c.scale > (double)0.99f && *timer3c.scale < 1.01f)
    {
        ++timer3c.cur;
        timer3c.curF = (float)(timer3c.curF + 1.0);
    }
    else
    {
        const float current = *timer3c.scale + timer3c.curF;
        timer3c.curF = current;
        timer3c.cur = (int)current;
    }
    return 0;
}
} // namespace th128
