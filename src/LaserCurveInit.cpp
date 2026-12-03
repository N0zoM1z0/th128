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

inline void StopEmbeddedAnimation(AnmVm *vm)
{
    if (vm->stopCallback != 0)
        vm->stopCallback(vm, 2);
    vm->currentFrame = 2;
    vm->Update();
    vm->flags = (vm->flags & ~0xC0U) | 0x20U;
}

inline void ScalePosition(ZunVec3 &point, float value)
{
    point.x *= value;
    point.y *= value;
    point.z *= value;
}

inline void SubtractPosition(ZunVec3 &point, const ZunVec3 &offset)
{
    point.x -= offset.x;
    point.y -= offset.y;
    point.z -= offset.z;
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
    StopEmbeddedAnimation(&vm0);
    const int color = state.color;
    AnmResource *resource = LaserAnimationResource();
    vm0.flags = (vm0.flags & 0xE18FFFFFU) | 0x01800000U;
    vm1.ResetForReuse();
    *reinterpret_cast<unsigned short *>(vm1.unknown4CC + 4) = 0x1010;
    resource->BindVmScript(&vm1, color + 0x38);
    StopEmbeddedAnimation(&vm1);
    const int count = state.curveParameter;
    vm1.flags = (vm1.flags & 0xE1FFFFFFU) | 0x01000000U;
    vertices = malloc(count * 56);
    samples = static_cast<Ow20CurveSample *>(malloc(count * sizeof(Ow20CurveSample)));

    LfbLaserSub &motion = subs[0];
    memcpy(&motion.position, &state.start, sizeof(motion.position));
    if (state.distance != 0.0f)
    {
        ZunVec3 offset;
        offset.SetPolarXY(state.angle, state.distance);
        motion.position.x += offset.x;
        motion.position.y += offset.y;
        memcpy(&state.start, &motion.position, sizeof(state.start));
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
    switch (motion)
    {
    case 2:
    {
        ZunVec3 point = origin;
        ZunVec3 velocity;
        velocity.z = 0.0f;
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
        const double elapsedWide = elapsed;
        const float integral = (float)floor(elapsedWide);
        const float fraction = (float)(elapsedWide - integral);
        ScalePosition(velocity, fraction);
        point += velocity;
        *out = point;
        *sampleSpeed = currentSpeed;
        *sampleAngle = heading;
        break;
    }
    case 1:
    {
        if (accelerationAngle < -990.0)
        {
            const float twiceMeanSpeed = speed + speed + elapsed * acceleration;
            ZunVec3 offset = direction;
            ScalePosition(offset, twiceMeanSpeed);
            ScalePosition(offset, (float)(elapsed + 1.0));
            ScalePosition(offset, 0.5f);
            offset += origin;
            *out = offset;
            *sampleSpeed = speed + elapsed * acceleration;
            *sampleAngle = angle;
        }
        else
        {
            const ZunVec3 initial = origin;
            ZunVec3 velocity, change;
            velocity.z = change.z = 0.0f;
            velocity.SetPolarXY(angle, speed);
            change.SetPolarXY(accelerationAngle, acceleration);
            velocity += change;
            ZunVec3 offset = velocity;
            ScalePosition(offset, elapsed);
            offset += initial;
            *out = offset;
            const float magnitudeSquared = velocity.x * velocity.x + velocity.y * velocity.y;
            *sampleSpeed = sqrtf(magnitudeSquared);
            *sampleAngle = atan2f(velocity.y, velocity.x);
        }
        break;
    }
    case 0:
    {
        ZunVec3 offset = direction;
        ScalePosition(offset, elapsed);
        ScalePosition(offset, speed);
        offset += origin;
        *out = offset;
        *sampleSpeed = speed;
        *sampleAngle = angle;
        break;
    }
    }
}

// 0x004301A0: move one older sample back from the immediately newer one.
void Ow20CurveInterval::SampleFromPrevious(const ZunVec3 *previous, ZunVec3 *out,
    float *sampleSpeed, float *sampleAngle, float previousSpeed, float previousAngle,
    float time) const
{
    switch (motion)
    {
    case 2:
    {
        ZunVec3 velocity;
        velocity.z = 0.0f;
        velocity.SetPolarXY(previousAngle, previousSpeed);
        const double timeWide = time;
        const float integral = (float)floor(timeWide);
        const float fraction = (float)(timeWide - integral);
        ZunVec3 offset = velocity;
        ScalePosition(offset, fraction);
        ZunVec3 point = *previous;
        SubtractPosition(point, offset);
        *out = point;
        *sampleSpeed = previousSpeed - acceleration;
        *sampleAngle = NormalizeAngle(previousAngle - accelerationAngle);
        velocity.SetPolarXY(*sampleAngle, *sampleSpeed);
        const float remainder = (float)(1.0 - time + integral);
        ScalePosition(velocity, remainder);
        point = *out;
        SubtractPosition(point, velocity);
        *out = point;
        break;
    }
    case 1:
    {
        if (accelerationAngle < -990.0)
        {
            const float step = previousSpeed - acceleration;
            ZunVec3 offset = direction;
            ScalePosition(offset, step);
            ZunVec3 point = *previous;
            SubtractPosition(point, offset);
            *out = point;
            *sampleSpeed = speed - acceleration;
            *sampleAngle = previousAngle;
        }
        else
        {
            ZunVec3 velocity, change;
            velocity.z = change.z = 0.0f;
            velocity.SetPolarXY(previousAngle, -previousSpeed);
            change.SetPolarXY(accelerationAngle, -acceleration);
            velocity += change;
            ZunVec3 point = *previous;
            point += velocity;
            *out = point;
            const float magnitudeSquared = velocity.x * velocity.x + velocity.y * velocity.y;
            *sampleSpeed = sqrtf(magnitudeSquared);
            *sampleAngle = atan2f(velocity.y, velocity.x);
        }
        break;
    }
    case 0:
    {
        ZunVec3 offset = direction;
        ScalePosition(offset, speed);
        ZunVec3 point = *previous;
        SubtractPosition(point, offset);
        *out = point;
        *sampleSpeed = speed;
        *sampleAngle = angle;
        break;
    }
    }
}

} // namespace th128
