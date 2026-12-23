#include "OpusWave20.hpp"
#include "AngleMath.hpp"
#include "AnmDraw.hpp"
#include "AnmResource.hpp"
#include "BulletLaunchViews.hpp"
#include "GuiLaserWave.hpp"
#include "ItemLaserHelpers.hpp"
#include "SoundManager.hpp"
#include "UpdateTimer.hpp"
#include <math.h>
#include <stdlib.h>

namespace AnmDrawLeaf {
int __stdcall TriangleStrip(AnmManager *manager, AnmVm *vm, const void *vertices, int vertexCount);
}

namespace th128 {
extern CoreFloat3 scriptMotionDefaults;
void BindPreparedBulletAnimation(AnmResource *, int, AnmVm *);

namespace {
struct CurveStripVertex
{
    ZunVec3 position;
    float rhw;
    unsigned int color;
    float u, v;
};
typedef char CurveStripVertexSize[(sizeof(CurveStripVertex) == 0x1c) ? 1 : -1];

const double kHalfPi = (double)1.5707963267948966f;
const double kPi = (double)3.1415926535897932f;
const double kTwoPi = (double)6.2831853071795865f;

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
    vm0.flags = (vm0.flags & 0xE18FFFFFU) | 0x01800000U;
    AnmResource *resource = LaserAnimationResource();
    AnmVm &endpoint = vm1;
    endpoint.ResetForReuse();
    endpoint.unknown4CC[4] = 0x10;
    endpoint.unknown4CC[5] = 0x10;
    resource->BindVmScript(&endpoint, color + 0x38);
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
    const float angle = state.angle;
    motion.angle = angle;
    motion.speed = state.speed;
    motion.velocity.SetPolarXY(angle, motion.speed);
    motion.velocity.z = 0.0f;
    for (int i = 0; i < state.curveParameter; ++i)
    {
        samples[i].position = motion.position;
        memcpy(&samples[i].velocity, &scriptMotionDefaults, sizeof(samples[i].velocity));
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
    const int initialTick = (int)initialTime;
    timer3c.curF = initialTime;
    timer3c.cur = initialTick;
    timer3c.prev = initialTick - 1;

    if (const Ow20CurveInterval *head = state.BorrowedIntervals())
    {
        intervals.next = head->next;
        intervals.previous = head->previous;
        intervals.start = head->start;
        intervals.end = head->end;
        intervals.motion = head->motion;
        intervals.direction = head->direction;
        intervals.origin = head->origin;
        intervals.angle = head->angle;
        intervals.speed = head->speed;
        intervals.acceleration = head->acceleration;
        intervals.accelerationAngle = head->accelerationAngle;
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
        intervals.origin = motion.position;
        intervals.end = 999999.0f;
        intervals.motion = 0;
    }
    samples[0].velocity = motion.velocity;
    for (int i = 0; i < state.curveParameter; ++i)
    {
        Ow20CurveSample &out = samples[i];
        float *const speed = &out.speed;
        const float previousSpeed = (&out)[-1].speed;
        const float previousAngle = (&out)[-1].angle;
        const float t = timer3c.curF - i;
        for (const Ow20CurveInterval *interval = &intervals; interval != 0; interval = interval->next)
        {
            if (!(interval->start <= t && t < interval->end))
                continue;
            if (i == 0)
                interval->Sample(&out.position, speed, &out.angle, t);
            else
            {
                interval->SampleFromPrevious(&samples[i - 1].position, &out.position, speed,
                    &out.angle, previousSpeed, previousAngle, t);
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

// 0x00430570: draw the sampled strip, then the endpoint VM when its timer allows it.
int Ow20LaserTwoVm::Slot05()
{
    float u = 0.0f;
    CurveStripVertex *vertices = static_cast<CurveStripVertex *>(this->vertices);
    const Ow20CurveSample *sample = this->samples;
    int i = 0;
    int count = this->state.curveParameter;
    if (count > 0) do
    {
        vertices[0].color = 0xFFFFFFFFU;
        vertices[0].rhw = 1.0f;
        vertices[0].u = u;
        vertices[0].v = this->vm0.textureRect[0][1];
        float blended0;
        if (i == 0)
            blended0 = (float)(sample->angle + kHalfPi);
        else
        {
            const float angle = NormalizeAngle((float)(sample->angle + kHalfPi));
            const float previous = NormalizeAngle((float)(sample[-1].angle + kHalfPi));
            float delta;
            if (previous - angle > kPi)
                delta = (float)(previous - (angle + kTwoPi));
            else if (angle - previous > kPi)
                delta = (float)(previous - (angle - kTwoPi));
            else
                delta = previous - angle;
            const float half = (float)(NormalizeAngle(delta) * 0.5);
            blended0 = angle + NormalizeAngle(half);
        }
        const float direction0 = NormalizeAngle(blended0);
        const float radius0 = (float)(this->state.value340 * 0.5);
        vertices[0].position.SetPolarXY(direction0, radius0);
        vertices[0].position.x += sample->position.x;
        vertices[0].position.y += sample->position.y;
        vertices[0].position.x = (float)(vertices[0].position.x + 128.0 + 192.0);
        vertices[0].position.y = (float)(vertices[0].position.y + 16.0);
        vertices[0].position.z = 0.0f;

        vertices[1].color = 0xFFFFFFFFU;
        vertices[1].rhw = 1.0f;
        vertices[1].u = u;
        vertices[1].v = this->vm0.textureRect[1][1];
        float blended1;
        if (i == 0)
            blended1 = (float)(sample->angle - kHalfPi);
        else
        {
            const float angle = NormalizeAngle((float)(sample->angle - kHalfPi));
            const float previous = NormalizeAngle((float)(sample[-1].angle - kHalfPi));
            float delta;
            if (previous - angle > kPi)
                delta = (float)(previous - (angle + kTwoPi));
            else if (angle - previous > kPi)
                delta = (float)(previous - (angle - kTwoPi));
            else
                delta = previous - angle;
            const float half = (float)(NormalizeAngle(delta) * 0.5);
            blended1 = angle + NormalizeAngle(half);
        }
        const float direction1 = NormalizeAngle(blended1);
        const float radius1 = (float)(this->state.value340 * 0.5);
        vertices[1].position.SetPolarXY(direction1, radius1);
        vertices[1].position.x += sample->position.x;
        vertices[1].position.y += sample->position.y;
        vertices[1].position.x = (float)(vertices[1].position.x + 128.0 + 192.0);
        vertices[1].position.y = (float)(vertices[1].position.y + 16.0);
        vertices[1].position.z = 0.0f;
        ++sample;
        vertices += 2;
        count = this->state.curveParameter;
        ++i;
        u = (float)(1.0 / (count - 1) + u);
    } while (i < count);
    AnmDrawLeaf::TriangleStrip(g_AnmManager, &this->vm0, this->vertices,
        this->state.curveParameter * 2);
    if (this->state.curveParameter >= this->timer3c.cur)
    {
        const ZunVec3 &last = this->samples[this->state.curveParameter - 1].position;
        this->vm1.secondaryPosition.x = (float)(last.x + 128.0 + 192.0);
        this->vm1.secondaryPosition.y = (float)(last.y + 16.0);
        this->vm1.secondaryPosition.z = last.z;
        this->vm1.Draw(g_AnmManager);
    }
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

namespace {
// The per-frame slots beyond the constructed prefix are still a physical view.
typedef int (__thiscall *FlagStep)(Ow20LaserTwoVm *);
struct CurveFrameSlots {
    void *unknown00[7];
    int (__thiscall *cancel)(Ow20LaserTwoVm *, int, int);
    int (__thiscall *cancelBox)(Ow20LaserTwoVm *, const ZunVec3 *, const ZunVec3 *, float, int, int);
    void *unknown24[4];
    FlagStep stepOne, stepFour, stepEight;
    FlagStep stepTen[3];
    FlagStep stepForty, stepThousand;
    void *unknown54[2];
    FlagStep stepHundred;
};

inline const CurveFrameSlots *FrameSlots(const Ow20LaserTwoVm *laser)
{
    return *reinterpret_cast<const CurveFrameSlots *const *>(laser);
}

inline void CountDown(LfbTimer &timer)
{
    timer.prev = timer.cur;
    const float speed = *timer.scale;
    if (speed > 0.99 && speed < 1.01f)
    {
        timer.curF = (float)(timer.curF - 1.0);
    }
    else
    {
        const float delta = (float)(speed * 1.0);
        timer.curF -= delta;
    }
    timer.cur = (int)timer.curF;
}

inline void CountUp(LfbTimer &timer)
{
    timer.prev = timer.cur;
    const float speed = *timer.scale;
    if (speed > 0.99 && speed < 1.01f)
    {
        ++timer.cur;
        timer.curF = (float)(timer.curF + 1.0);
    }
    else
    {
        const float current = speed + timer.curF;
        timer.curF = current;
        timer.cur = (int)current;
    }
}
}

// 0x004304F0: pick the interval that owns time, then select the sampler.
void SampleCurveAt(const Ow20CurveInterval *interval, float *speed, float *angle,
    ZunVec3 *point, const ZunVec3 *previous, float previousSpeed, float previousAngle,
    float time, int havePrevious)
{
    for (; interval != 0; interval = interval->next)
    {
        if (!(interval->start <= time && time < interval->end))
            continue;
        if (havePrevious == 0)
            interval->Sample(point, speed, angle, time);
        else
            interval->SampleFromPrevious(previous, point, speed, angle, previousSpeed, previousAngle, time);
        break;
    }
}

// 0x0042F7F0: run pending EX steps, update the trail, and test its segments.
int Ow20LaserTwoVm::Slot04()
{
    unsigned int &active = *reinterpret_cast<unsigned int *>(pad598);
    int rescan;
    do
    {
        Slot01();
        if (active == 0)
            break;
        rescan = 0;
        if (active & 1U) rescan = FrameSlots(this)->stepOne(this);
        if (active & 4U) rescan += FrameSlots(this)->stepFour(this);
        if (active & 8U) rescan += FrameSlots(this)->stepEight(this);
        if (active & 0x10U)
        {
            const int mode = *reinterpret_cast<const int *>(subs[4].unknown28 + 4);
            FlagStep step;
            switch (mode)
            {
            case 0: step = FrameSlots(this)->stepTen[0]; break;
            case 1: step = FrameSlots(this)->stepTen[1]; break;
            case 2: step = FrameSlots(this)->stepTen[2]; break;
            default: goto afterTurn;
            }
            rescan += step(this);
        }
afterTurn:
        if (active & 0x40U) rescan += FrameSlots(this)->stepForty(this);
        if (active & 0x1000U) rescan += FrameSlots(this)->stepThousand(this);
        if (active & 0x100U) rescan += FrameSlots(this)->stepHundred(this);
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
                CountDown(delay);
            }
        }
        if (f5b4 != 0)
            --f5b4;
    } while (rescan != 0);

    int havePrevious = 0;
    // The standalone sampler ignores the previous sample. Start with a valid
    // pointer rather than loading before the buffer on the first iteration.
    const Ow20CurveSample *previous = samples;
    Ow20CurveSample *current = samples;
    for (int i = 0; i < state.curveParameter; ++i, ++current)
    {
        Ow20CurveSample &sample = *current;
        // Test the elapsed time before narrowing the sampler argument.
        const double sampleTime = (double)timer3c.curF - i;
        if (sampleTime >= 0.0f)
        {
            SampleCurveAt(&intervals, &sample.speed, &sample.angle, &sample.position,
                &previous->position, previous->speed, previous->angle, (float)sampleTime, havePrevious);
            havePrevious = 1;
        }
        else
        {
            memcpy(&sample.position, &state.start, sizeof(sample.position));
            memcpy(&sample.velocity, &scriptMotionDefaults, sizeof(sample.velocity));
            sample.angle = state.angle;
            sample.speed = state.speed;
        }
        previous = &sample;
    }

    if (timer5a0.cur <= 0 && !(active & 0x100U))
    {
        int i;
        for (i = 0; i < state.curveParameter; ++i)
        {
            ZunVec3 center;
            center.z = 0.0f;
            center.SetPolarXY(subs[0].angle, subs[0].length);
            center += subs[0].position;
            const ZunVec3 &p = samples[i].position;
            const float width = subs[0].width;
            if (p.x + width <= -192.0 || p.x - width >= 192.0 ||
                p.y + width <= 0.0 || p.y - width >= 448.0)
                continue;
            break;
        }
        if (i >= state.curveParameter)
            return 1;
    }
    else
    {
        CountDown(timer5a0);
    }

    float lengthSoFar = 0.0f;
    int grazed = 0;
    for (int i = 0; i < state.curveParameter - 1; ++i)
    {
        const Ow20CurveSample &sample = samples[i];
        ZunVec3 center;
        center.z = 0.0f;
        center.SetPolarXY(sample.angle, (float)(sample.speed * 0.5));
        center += sample.position;
        lengthSoFar += sample.speed;
        if (!(lengthSoFar >= 16.0f))
            continue;
        const CoreFloat3 p = { center.x, center.y, center.z };
        const float halfWidth = (float)(subs[0].width * 0.5);
        const int result = g_EnemyFramePlayer->CollideBox(&p, sample.angle, halfWidth, sample.speed);
        if (result == 1)
        {
            const ZunVec3 extent = { 32.0f, 32.0f, 0.0f };
            FrameSlots(this)->cancelBox(this, &g_EnemyFramePlayer->position, &extent, 0.0f, 0, 1);
        }
        else if (result == 2 && !grazed && timer28.cur % 3 == 0)
        {
            grazed = 1;
        }
    }
    vm1.Update();
    CountUp(timer28);
    CountUp(timer3c);
    return 0;
}

namespace {
inline void StoreCurveWord(float &field, int value)
{
    memcpy(&field, &value, sizeof(value));
}
}

// 0x004308D0: consume synchronous and asynchronous curve-laser EX commands.
void Ow20LaserTwoVm::Slot01()
{
    unsigned int &active = *reinterpret_cast<unsigned int *>(pad598);
    while (commandIndex594 < 18)
    {
        const int index = commandIndex594;
        EnemyShooterCommand &command = state.commands[index];
        const unsigned int type = command.type;
        if (type == 0 || (command.asyncFlag == 0 && active != 0) || (type & active))
            break;
        switch (type)
        {
        case 1:
            active |= 1U;
            SetUpdateTimerCurrent(reinterpret_cast<ZunTimer *>(&subs[0].timer), 0);
            ++commandIndex594;
            subs[1].length = 0.0f;
            break;
        case 4:
        {
            IlCurveObj *curve = reinterpret_cast<IlCurveObj *>(this);
            Ow20CurveInterval *interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode((float)command.operand[1]));
            interval->motion = 1;
            const Ow20CurveInterval *previous = interval->previous;
            previous->Sample(&interval->origin, &interval->speed, &interval->angle, previous->end);
            interval->origin.z = 0.0f;
            interval->direction.SetPolarXY(interval->angle, 1.0f);
            interval->direction.z = 0.0f;
            interval->acceleration = command.r;
            interval->accelerationAngle = command.s;
            if (command.operand[0] >= 0)
            {
                const float end = (float)((double)command.operand[1] + command.operand[0]);
                interval->end = end;
                interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode(end));
                interval->motion = 0;
                const Ow20CurveInterval *previous = interval->previous;
                previous->Sample(&interval->origin, &interval->speed, &interval->angle, previous->end);
                interval->origin.z = 0.0f;
                interval->direction.SetPolarXY(interval->angle, 1.0f);
                interval->direction.z = 0.0f;
            }
            interval->end = 999999.0f;
            ++commandIndex594;
            break;
        }
        case 8:
        {
            IlCurveObj *curve = reinterpret_cast<IlCurveObj *>(this);
            Ow20CurveInterval *interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode((float)command.operand[1]));
            interval->motion = 2;
            const Ow20CurveInterval *previous = interval->previous;
            previous->Sample(&interval->origin, &interval->speed, &interval->angle, previous->end);
            interval->origin.z = 0.0f;
            interval->direction.SetPolarXY(interval->angle, 1.0f);
            interval->direction.z = 0.0f;
            interval->acceleration = command.r;
            interval->accelerationAngle = command.s;
            if (command.operand[0] >= 0)
            {
                const float end = (float)((double)command.operand[1] + command.operand[0]);
                interval->end = end;
                interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode(end));
                interval->motion = 0;
                const Ow20CurveInterval *previous = interval->previous;
                previous->Sample(&interval->origin, &interval->speed, &interval->angle, previous->end);
                interval->origin.z = 0.0f;
                interval->direction.SetPolarXY(interval->angle, 1.0f);
                interval->direction.z = 0.0f;
            }
            interval->end = 999999.0f;
            ++commandIndex594;
            break;
        }
        case 0x10:
            active |= type;
            subs[4].position.y = command.r;
            subs[4].position.x = command.s > -999.0 ? command.s : subs[0].speed;
            SetUpdateTimerCurrent(reinterpret_cast<ZunTimer *>(&subs[3].timer), 0);
            StoreCurveWord(subs[4].width, command.operand[0]);
            StoreCurveWord(subs[4].speed, command.operand[1]);
            *reinterpret_cast<int *>(&subs[4].unknown28[0]) = 0;
            ++commandIndex594;
            *reinterpret_cast<int *>(&subs[4].unknown28[4]) = command.operand[2];
            break;
        case 0x40:
            if (command.operand[0] > 0)
            {
                active |= type;
                subs[5].position.x = command.r > 0.0f ? command.r : subs[0].speed;
                --command.operand[0];
                StoreCurveWord(subs[5].speed, command.operand[0]);
                StoreCurveWord(subs[5].width, 0);
                ++commandIndex594;
                *reinterpret_cast<int *>(&subs[5].unknown28[0]) = command.operand[1];
            }
            else
            {
                ++commandIndex594;
            }
            break;
        case 0x80:
            f5b4 = command.operand[0];
            ++commandIndex594;
            break;
        case 0x100:
            active |= type;
            subs[11].timer.SetInt(command.operand[0]);
            ++commandIndex594;
            StoreCurveWord(subs[12].width, command.operand[1]);
            break;
        case 0x200:
        {
            AnmResource *resource = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource;
            const int script = g_BulletLaunchTypes[command.operand[0]].mainScript + command.operand[1];
            vm0.ResetForReuse();
            *reinterpret_cast<unsigned short *>(vm0.unknown4CC + 4) = 0x1010;
            resource->BindVmScript(&vm0, script);
            ++commandIndex594;
            break;
        }
        case 0x400:
            ++commandIndex594;
            state0C = 3;
            break;
        case 0x800:
            g_SoundManager.PlaySfxWithPan(command.operand[0], subs[0].position.x);
            ++commandIndex594;
            break;
        case 0x1000:
            active |= type;
            subs[6].timer.SetInt(command.operand[0]);
            ++commandIndex594;
            break;
        case 0x2000:
        {
            EnemyShooter shooter;
            memset(&shooter, 0, sizeof(shooter));
            shooter.field374 = -1;
            reinterpret_cast<ZunVec3 *>(&shooter.position)->SetPolarXY(subs[0].angle, subs[0].length);
            const unsigned int packed = command.operand[0];
            const unsigned int cancel = packed & 0x80000000U;
            shooter.position.x += subs[0].position.x;
            shooter.type = (packed >> 16) & 0xFF;
            shooter.position.y += subs[0].position.y;
            shooter.aimMode = (unsigned short)((packed >> 24) & 0x7F);
            shooter.color = (packed >> 8) & 0xFF;
            shooter.position.z = 0.0f;
            shooter.speed1 = command.r;
            shooter.ways = (short)command.operand[1];
            shooter.speed2 = command.s;
            ++commandIndex594;
            const EnemyShooterCommand &lookahead = *(&command + 1);
            shooter.flags36C = lookahead.operand[1];
            shooter.angle1 = lookahead.r;
            shooter.field378 = packed & 0xFF;
            shooter.layers = (short)lookahead.operand[0];
            shooter.angle2 = lookahead.s;
            memcpy(shooter.commands, state.commands, sizeof(shooter.commands));
            ShootEnemyVolley(&shooter);
            ++commandIndex594;
            if (cancel != 0)
            {
                FrameSlots(this)->cancel(this, 0, 0);
                ++commandIndex594;
            }
            break;
        }
        case 0x8000:
            subs[0].id = command.operand[0];
            commandIndex594 = index + 1;
            break;
        case 0x10000:
            commandIndex594 = command.operand[0];
            break;
        case 0x100000:
            if (command.operand[0] != 0)
                vm0.flags = (vm0.flags & ~0xC0U) | 0x20U;
            else
                vm0.flags &= ~0xE0U;
            ++commandIndex594;
            break;
        case 0x80000000U:
            if (command.operand[0] > 0)
            {
                active |= type;
                subs[5].timer.SetInt(command.operand[0]);
                ++commandIndex594;
            }
            else
            {
                commandIndex594 = index + 1;
            }
            break;
        default:
            ++commandIndex594;
            break;
        }
    }
}

} // namespace th128
