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

__forceinline void ResolveCancelEffect(AnmId &effect)
{
    if (g_AnmManager->GetVmById(effect) == 0)
        effect.id = 0;
}

inline void ResolveCancelEffectPtr(AnmId &effect)
{
    AnmHelpers::ResolveVmIdPtr(&effect);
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

// 0x0042C180: cut a line at canceled midpoint samples, keeping its first
// surviving run in this object and spawning separate lasers for later runs.
int Ow20LaserThreeVm::CancelInBox(const ZunVec3 *center, const ZunVec3 *extent,
    float angle, int, int skipProtected)
{
    if (skipProtected != 0 && f5b4 != 0)
        return 0;

    LfbLaserSub &motion = subs[0];
    const ZunVec3 origin = motion.position;
    float along = 8.0f;
    int hits = 0;
    int samples = 0;
    unsigned char canceled[256];
    memset(canceled, 0, sizeof(canceled));

    const float dx = motion.position.x - center->x;
    const float dy = motion.position.y - center->y;
    const float rotation = -angle;
    const float sine = sinf(rotation);
    const float cosine = cosf(rotation);
    const float rotatedX = dx * cosine - dy * sine;
    CoreFloat2 boxPoint;
    boxPoint.y = dx * sine + dy * cosine;
    boxPoint.x = rotatedX;

    ZunVec3 boxStep;
    boxStep.SetPolarXY(NormalizeAngle(motion.angle - angle), 8.0f);
    boxStep.z = 0.0f;
    const float halfX = (float)(extent->x * 0.5);
    const float halfY = (float)(extent->y * 0.5);
    boxPoint.x = boxStep.x + boxPoint.x;
    boxPoint.y = boxStep.y + boxPoint.y;
    const float halfStepZ = boxStep.z;
    boxStep += boxStep;

    ZunVec3 step;
    step.SetPolarXY(motion.angle, 8.0f);
    CoreFloat3 positionScratch = {step.x + motion.position.x,
        step.y + motion.position.y, (float)(motion.position.z + 0.0)};
    CoreFloat3 point = positionScratch;
    point.z = 0.0f; // Effects are on the plane; the saved laser origin is not.
    step.x += step.x;
    step.y += step.y;
    step.z = halfStepZ + halfStepZ;

    if (16.0 <= motion.length)
    {
        do
        {
            if (!(boxPoint.x < -halfX || boxPoint.x > halfX ||
                  boxPoint.y < -halfY || boxPoint.y > halfY))
            {
                ++hits;
                canceled[samples] = 1;
                const int type = vmType5B8;
                // The lower two families validate the returned temporary ID
                // inline; the upper family calls the pointer-based helper.
                if (type < 17 || type == 29 || type == 34)
                {
                    EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
                    ResolveCancelEffect(resource->Create(23, LinePacket(state).color * 2 + 0x151, &point));
                }
                else if (type < 26 || type == 30)
                {
                    EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
                    ResolveCancelEffect(resource->Create(23, LinePacket(state).color * 2 + 0x171, &point));
                }
                else if (type < 28)
                {
                    EnemyWorldAnimationResource *resource = reinterpret_cast<EnemyWorldAnimationResource *>(g_CardEffectResources->resource);
                    ResolveCancelEffectPtr(resource->Create(23, LinePacket(state).color * 2 + 0x181, &point));
                }
            }
            ++samples;
            point.x += step.x;
            point.y += step.y;
            point.z += step.z;
            boxPoint.x += boxStep.x;
            boxPoint.y += boxStep.y;
            along = (float)(along + 16.0);
        } while (along + 8.0 <= motion.length);

        if (hits != 0)
        {
            if (hits >= samples)
            {
                motion.unknown28[4] = 1;
                return hits;
            }

            int cursor = 0;
            while (cursor < samples && canceled[cursor])
                ++cursor;
            if (cursor != 0)
            {
                const float first = (float)cursor;
                const ZunVec3 offset = {step.x * first, step.y * first, step.z * first};
                motion.position += offset;
                const double lost = first * 16.0;
                motion.length = (float)(motion.length - lost);
                if (motion.length > 24.0f)
                {
                    LinePacket(state).shooterY = motion.length;
                    *reinterpret_cast<float *>(motion.unknown28) = (float)lost;
                }
                else
                {
                    motion.unknown28[4] = 1;
                    return hits;
                }
            }

            int kept = 0;
            while (cursor < samples && !canceled[cursor])
            {
                ++cursor;
                ++kept;
            }
            if (cursor < samples)
            {
                const double keptLength = kept * 16.0;
                LinePacket(state).shooterY = (float)(LinePacket(state).shooterY - (motion.length - keptLength));
                motion.length = (float)keptLength;
                if (motion.length < 24.0f)
                    motion.unknown28[4] = 1;

                GlwLaserMgr *manager = g_GlwLaserMgr;
                while (cursor < samples)
                {
                    while (cursor < samples && canceled[cursor])
                        ++cursor;
                    if (cursor >= samples)
                        break;
                    const int first = cursor;
                    int count = 0;
                    do
                    {
                        if (canceled[cursor])
                            break;
                        ++cursor;
                        ++count;
                    } while (cursor < samples);

                    EnemyLaserLinePacket packet = LinePacket(state);
                    packet.shooterX = (float)(count * 16.0);
                    packet.shooterY = packet.shooterX;
                    if (!(packet.shooterX > 24.0f))
                        continue;
                    const float start = (float)first;
                    const ZunVec3 offset = {step.x * start, step.y * start, step.z * start};
                    positionScratch.x = origin.x + offset.x;
                    positionScratch.y = origin.y + offset.y;
                    positionScratch.z = origin.z + offset.z;
                    memcpy(&packet.start, &positionScratch, sizeof(positionScratch));

                    int &laserCount = manager->count5d4;
                    if (laserCount < 256)
                    {
                        ++manager->nextId5d8;
                        int &id = manager->nextId5d8;
                        if (id < 0x10000)
                            id = 0x10000;
                        LfbLaserBase *laser = new Ow20LaserThreeVm();
                        laser->subs[0].id = id;
                        LfbLaserBase *tail = reinterpret_cast<LfbLaserBase *>(manager->tail5d0);
                        laser->prev04 = tail;
                        tail->next08 = laser;
                        ++laserCount;
                        manager->tail5d0 = reinterpret_cast<GlwLaserBase *>(laser);
                        laser->Slot03(&packet);
                        manager = g_GlwLaserMgr;
                    }
                }
            }
        }
    }
    return hits;
}
} // namespace th128
