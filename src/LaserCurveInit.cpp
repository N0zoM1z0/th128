#include "OpusWave20.hpp"
#include "AngleMath.hpp"
#include "AnmResource.hpp"
#include "GuiLaserWave.hpp"
#include "SoundManager.hpp"
#include <math.h>
#include <stdlib.h>

namespace th128 {
extern CoreFloat3 scriptMotionDefaults;
void BindPreparedBulletAnimation(AnmResource *, int, AnmVm *);

namespace {
struct LaserResourceView {
    unsigned char unknown00[0x5F4];
    AnmResource *resource;
};

inline AnmResource *LaserAnimationResource()
{
    return reinterpret_cast<const LaserResourceView *>(g_GlwLaserMgr)->resource;
}

int __fastcall ResolveCurveAnmFile(AnmVm *vm, int)
{
    return reinterpret_cast<const Ow20LaserTwoVm *>(vm->unknown4E4)->vmColor5BC + 0x234;
}

inline void CopyCurveInterval(Ow20CurveInterval *out, const Ow20CurveInterval *in)
{
    out->next = in->next;
    out->previous = in->previous;
    out->start = in->start;
    out->end = in->end;
    out->motion = in->motion;
    out->direction = in->direction;
    out->origin = in->origin;
    out->angle = in->angle;
    out->speed = in->speed;
    out->acceleration = in->acceleration;
    out->accelerationAngle = in->accelerationAngle;
}
}

int Ow20LaserTwoVm::Slot03(const void *packet)
{
    static_cast<EnemyLaserCurvePacket &>(state) = *static_cast<const EnemyLaserCurvePacket *>(packet);
    state0C = 2;
    type10 = 2;
    vmType5B8 = state.type;
    vmColor5BC = state.color;
    vm0.ResetForReuse();
    vm0.anmFileResolver = ResolveCurveAnmFile;
    vm0.unknown4E4 = reinterpret_cast<unsigned int>(this);
    BindPreparedBulletAnimation(LaserAnimationResource(), vmType5B8 + 0x11F, &vm0);
    if (vm0.stopCallback != 0)
        vm0.stopCallback(&vm0, 2);
    vm0.currentFrame = 2;
    vm0.Update();
    vm0.flags = (vm0.flags & ~0xC0U) | 0x20U;
    vm0.flags = (vm0.flags & 0xE18FFFFFU) | 0x01800000U;

    AnmResource *resource = LaserAnimationResource();
    const int color = state.color;
    vm1.ResetForReuse();
    *reinterpret_cast<unsigned short *>(vm1.unknown4CC + 4) = 0x1010;
    resource->BindVmScript(&vm1, color + 0x38);
    if (vm1.stopCallback != 0)
        vm1.stopCallback(&vm1, 2);
    vm1.currentFrame = 2;
    vm1.Update();
    vm1.flags = (vm1.flags & ~0xC0U) | 0x20U;
    const int count = state.curveParameter;
    vm1.flags = (vm1.flags & 0xE1FFFFFFU) | 0x01000000U;
    vertices = malloc(count * 56);
    samples = static_cast<Ow20CurveSample *>(malloc(count * sizeof(Ow20CurveSample)));

    LfbLaserSub &motion = subs[0];
    motion.position.x = state.start.x;
    motion.position.y = state.start.y;
    motion.position.z = state.start.z;
    if (state.distance != 0.0f)
    {
        ZunVec3 offset;
        offset.SetPolarXY(state.angle, state.distance);
        motion.position.x += offset.x;
        motion.position.y += offset.y;
        state.start.x = motion.position.x;
        state.start.y = motion.position.y;
        state.start.z = motion.position.z;
        state.distance = 0.0f;
    }
    motion.width = state.value340;
    motion.angle = state.angle;
    motion.speed = state.speed;
    motion.velocity.SetPolarXY(motion.angle, motion.speed);
    motion.velocity.z = 0.0f;
    for (int i = 0; i < state.curveParameter; ++i)
    {
        samples[i].position = motion.position;
        samples[i].velocity.x = scriptMotionDefaults.x;
        samples[i].velocity.y = scriptMotionDefaults.y;
        samples[i].velocity.z = scriptMotionDefaults.z;
        samples[i].angle = state.angle;
        samples[i].speed = state.speed;
    }

    const float initialTime = state.InitialTime();
    if (!(timer3c.flags & 1U))
    {
        timer3c.curF = 0.0f;
        timer3c.cur = 0;
        timer3c.prev = -999999;
        timer3c.scale = &g_LfbTimeScale;
        timer3c.flags |= 1U;
    }
    timer3c.curF = initialTime;
    timer3c.cur = (int)initialTime;
    timer3c.prev = timer3c.cur - 1;

    if (state.BorrowedIntervals() != 0)
    {
        CopyCurveInterval(&intervals, state.BorrowedIntervals());
        Ow20CurveInterval *dest = &intervals;
        for (const Ow20CurveInterval *src = state.BorrowedIntervals(); src != 0; src = src->next)
        {
            if (src->next != 0)
            {
                dest->next = new Ow20CurveInterval;
                CopyCurveInterval(dest->next, src->next);
                dest = dest->next;
            }
        }
        state.ClearBorrowedIntervals();
        commandIndex594 = 99;
    }
    else
    {
        intervals.next = 0;
        intervals.speed = motion.speed;
        intervals.angle = NormalizeAngle(motion.angle);
        intervals.direction.SetPolarXY(motion.angle, 1.0f);
        intervals.direction.z = 0.0f;
        intervals.start = 0.0f;
        intervals.end = 999999.0f;
        intervals.motion = 0;
        intervals.origin = motion.position;
    }
    samples[0].velocity = motion.velocity;
    for (int i = 0; i < state.curveParameter; ++i)
    {
        Ow20CurveSample &out = samples[i];
        const float t = timer3c.curF - i;
        for (const Ow20CurveInterval *interval = &intervals; interval != 0; interval = interval->next)
        {
            if (!(interval->start <= t && t < interval->end))
                continue;
            if (i == 0)
                interval->Sample(&out.position, &out.speed, &out.angle, t);
            else
            {
                const Ow20CurveSample &previous = samples[i - 1];
                interval->SampleFromPrevious(&previous.position, &out.position, &out.speed,
                    &out.angle, previous.speed, previous.angle, t);
            }
            break;
        }
    }
    timer5a0.SetInt(30);
    if (state.sound >= 0)
        g_SoundManager.PlaySfxWithPan(state.sound, 0.0f);
    timer28.SetInt(0);
    return 0;
}

// 0x0042FD80: sample an interval independently of its neighboring samples.
void Ow20CurveInterval::Sample(ZunVec3 *out, float *sampleSpeed, float *sampleAngle, float time) const
{
    const float elapsed = time - start;
    if (motion == 0)
    {
        out->x = origin.x + speed * elapsed * direction.x;
        out->y = origin.y + speed * elapsed * direction.y;
        out->z = origin.z + speed * elapsed * direction.z;
        *sampleSpeed = speed;
        *sampleAngle = angle;
    }
    else if (motion == 1)
    {
        if (accelerationAngle < -990.0)
        {
            const double distance = (elapsed + 1.0) * (speed + speed + elapsed * acceleration) * 0.5;
            out->x = (float)(origin.x + direction.x * distance);
            out->y = (float)(origin.y + direction.y * distance);
            out->z = (float)(origin.z + direction.z * distance);
            *sampleSpeed = speed + elapsed * acceleration;
            *sampleAngle = angle;
        }
        else
        {
            const ZunVec3 initial = origin;
            ZunVec3 velocity = { 0.0f, 0.0f, 0.0f };
            ZunVec3 change = { 0.0f, 0.0f, 0.0f };
            velocity.SetPolarXY(angle, speed);
            change.SetPolarXY(accelerationAngle, acceleration);
            velocity += change;
            out->x = initial.x + elapsed * velocity.x;
            out->y = initial.y + elapsed * velocity.y;
            out->z = initial.z + elapsed * velocity.z;
            *sampleSpeed = (float)sqrt((double)velocity.x * velocity.x + (double)velocity.y * velocity.y);
            *sampleAngle = (float)atan2((double)velocity.y, (double)velocity.x);
        }
    }
    else if (motion == 2)
    {
        ZunVec3 point = origin;
        ZunVec3 velocity = { 0.0f, 0.0f, 0.0f };
        float heading = angle;
        float currentSpeed = speed;
        const int whole = (int)elapsed;
        for (int i = 0; i < whole; ++i)
        {
            velocity.SetPolarXY(heading, currentSpeed);
            heading = NormalizeAngle(heading + accelerationAngle);
            currentSpeed += acceleration;
            point += velocity;
        }
        velocity.SetPolarXY(heading, currentSpeed);
        const float fraction = elapsed - (float)floor((double)elapsed);
        out->x = point.x + velocity.x * fraction;
        out->y = point.y + velocity.y * fraction;
        out->z = point.z + velocity.z * fraction;
        *sampleSpeed = currentSpeed;
        *sampleAngle = heading;
    }
}

// 0x004301A0: move one older sample back from the immediately newer one.
void Ow20CurveInterval::SampleFromPrevious(const ZunVec3 *previous, ZunVec3 *out,
    float *sampleSpeed, float *sampleAngle, float previousSpeed, float previousAngle,
    float time) const
{
    if (motion == 0)
    {
        out->x = previous->x - speed * direction.x;
        out->y = previous->y - speed * direction.y;
        out->z = previous->z - speed * direction.z;
        *sampleSpeed = speed;
        *sampleAngle = angle;
    }
    else if (motion == 1)
    {
        if (accelerationAngle < -990.0)
        {
            const float step = previousSpeed - acceleration;
            out->x = previous->x - step * direction.x;
            out->y = previous->y - step * direction.y;
            out->z = previous->z - step * direction.z;
            *sampleSpeed = speed - acceleration;
            *sampleAngle = previousAngle;
        }
        else
        {
            ZunVec3 velocity = { 0.0f, 0.0f, 0.0f };
            ZunVec3 change = { 0.0f, 0.0f, 0.0f };
            velocity.SetPolarXY(previousAngle, -previousSpeed);
            change.SetPolarXY(accelerationAngle, -acceleration);
            velocity += change;
            *out = *previous;
            *out += velocity;
            *sampleSpeed = (float)sqrt((double)velocity.x * velocity.x + (double)velocity.y * velocity.y);
            *sampleAngle = (float)atan2((double)velocity.y, (double)velocity.x);
        }
    }
    else if (motion == 2)
    {
        ZunVec3 velocity = { 0.0f, 0.0f, 0.0f };
        velocity.SetPolarXY(previousAngle, previousSpeed);
        const double integral = floor((double)time);
        const float fraction = time - (float)integral;
        out->x = previous->x - fraction * velocity.x;
        out->y = previous->y - fraction * velocity.y;
        out->z = previous->z - fraction * velocity.z;
        *sampleSpeed = previousSpeed - acceleration;
        *sampleAngle = NormalizeAngle(previousAngle - accelerationAngle);
        velocity.SetPolarXY(*sampleAngle, *sampleSpeed);
        const float remainder = (float)(1.0 - time + integral);
        out->x -= remainder * velocity.x;
        out->y -= remainder * velocity.y;
        out->z -= remainder * velocity.z;
    }
}

} // namespace th128
