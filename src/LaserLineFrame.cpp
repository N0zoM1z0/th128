#include "OpusWave20.hpp"
#include "AngleMath.hpp"
#include "AnmHelpers.hpp"
#include "AnmResource.hpp"
#include "CardActivityViews.hpp"
#include "EnemyDeath.hpp"
#include "EnemyFrame.hpp"
#include "GuiLaserWave.hpp"
#include "Laser.hpp"
#include "LaserMotherHelpers.hpp"
#include "PlayerGraze.hpp"
#include <math.h>

namespace th128 {
static inline float ScaleFrames(const float &speed, const float &frames)
{
    return speed * frames;
}
static inline void AdvanceDelayTimer(LfbTimer &timer, float frames)
{
    timer.prev = timer.cur;
    float *speed = timer.scale;
    if (*speed > (double)0.99f && *speed < 1.01f)
        timer.curF += frames;
    else
        timer.curF += ScaleFrames(*speed, frames);
    timer.cur = (int)timer.curF;
}
namespace {
struct LineVector : ZunVec3 {
    LineVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};

inline LineVector operator*(const ZunVec3 &vector, float scale)
{
    return LineVector(vector.x * scale, vector.y * scale, vector.z * scale);
}

inline EnemyLaserLinePacket &LinePacket(Ow20LaserState &state)
{
    return reinterpret_cast<EnemyLaserLinePacket &>(state);
}

inline void SetLineScale(float &component, unsigned int &flags, double ratio)
{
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
            if (subs[5].timer.cur <= 0)
            {
                active ^= 0x80000000U;
                ++rescan;
            }
            else
            {
                AdvanceDelayTimer(subs[5].timer, -1.0f);
            }
        }
        if (f5b4 != 0)
            --f5b4;
    } while (rescan != 0);

    // Bounds and collision only observe XY. SetPolarXY leaves Z alone.
    if (subs[0].length < LinePacket(state).shooterY)
    {
        subs[0].length += subs[0].speed * g_LfbTimeScale;
        if (subs[0].length > LinePacket(state).shooterY)
            subs[0].length = LinePacket(state).shooterY;
    }
    else
    {
        *reinterpret_cast<float *>(subs[0].unknown28) += subs[0].speed * g_LfbTimeScale;
        ZunVec3 point;
        point.x = subs[0].velocity.x * g_LfbTimeScale;
        point.y = subs[0].velocity.y * g_LfbTimeScale;
        point.z = subs[0].velocity.z * g_LfbTimeScale;
        subs[0].position += point;
        if (LinePacket(state).shooterZ > 0.0f && subs[0].length + *reinterpret_cast<float *>(subs[0].unknown28) > LinePacket(state).shooterZ)
        {
            LinePacket(state).shooterY = subs[0].length = LinePacket(state).shooterZ - *reinterpret_cast<float *>(subs[0].unknown28);
            if (subs[0].length <= 0.0f)
                return 1;
        }
    }

    if (timer5a0.cur <= 0)
    {
        ZunVec3 point;
        point.SetPolarXY(subs[0].angle, subs[0].length);
        point += subs[0].position;
        if (PlayfieldPoint(subs[0].position).IsOutsidePlayfield(subs[0].width, subs[0].width) &&
            PlayfieldPoint(point).IsOutsidePlayfield(subs[0].width, subs[0].width))
            return 1;
    }
    else
    {
        reinterpret_cast<ZunTimer &>(timer5a0).Add(-1.0f);
    }

    if (subs[0].length > 16.0f && subs[0].width > 3.0f)
    {
        ZunVec3 point;
        point.SetPolarXY(subs[0].angle, (float)(subs[0].length / 10.0));
        point += subs[0].position;
        const float hitWidth = (float)(subs[0].width < 32.0f
            ? subs[0].width * 0.5 : subs[0].width - (16.0 + subs[0].width) * 0.5);
        const float hitLength = (float)((subs[0].length * 4.0) / 5.0);
        const int collision = g_EnemyFramePlayer->CollideBox(
            reinterpret_cast<const CoreFloat3 *>(&point), subs[0].angle, hitWidth, hitLength);
        if (collision == 1)
        {
            const ZunVec3 extent = {32.0f, 32.0f, 0.0f};
            CancelInBox(&g_EnemyFramePlayer->position, &extent, 0.0f, 0, 1);
        }
        else if (collision == 2)
        {
            if (timer28.cur % 3 == 0)
                RegisterPlayerGraze(reinterpret_cast<const CoreFloat3 *>(&g_EnemyFramePlayer->position));
            reinterpret_cast<ZunTimer &>(timer28).Increment();
        }
    }

    AnmVm &main = reinterpret_cast<AnmVm &>(vm0);
    SetLineScale(main.scaleX, main.flags, (double)subs[0].width / reinterpret_cast<AnmVm &>(vm0).anmFileEntry->spriteWidth);
    SetLineScale(main.scaleY, main.flags, (double)subs[0].length / reinterpret_cast<AnmVm &>(vm0).anmFileEntry->spriteHeight);
    main.Update();
    if (*reinterpret_cast<float *>(subs[0].unknown28) == 0.0f)
        reinterpret_cast<AnmVm &>(vm1).Update();
    reinterpret_cast<AnmVm &>(vm2).Update();

    timer3c.prev = timer3c.cur;
    if (*timer3c.scale > (double)0.99f && *timer3c.scale < 1.01f)
    {
        ++timer3c.cur;
        timer3c.curF += 1.0f;
    }
    else
    {
        timer3c.curF += *timer3c.scale;
        timer3c.cur = (int)timer3c.curF;
    }
    return 0;
}
} // namespace th128
