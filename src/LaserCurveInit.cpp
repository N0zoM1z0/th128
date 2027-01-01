#include "OpusWave20.hpp"
#include "AngleMath.hpp"
#include "AnmDraw.hpp"
#include "AnmResource.hpp"
#include "BulletLaunchViews.hpp"
#include "GuiLaserWave.hpp"
#include "ItemLaserHelpers.hpp"
#include "Laser.hpp"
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

// The initializer calls AnmVm::Update itself, twice. That is what makes the
// compiler align its frame, and through it SampleAt's.
inline void NotifyAnimationStop(AnmVm *vm)
{
    if (vm->stopCallback != 0)
        vm->stopCallback(vm, 2);
    vm->currentFrame = 2;
}

inline void MarkAnimationStopped(AnmVm *vm)
{
    vm->flags = (vm->flags & ~0xC0U) | 0x20U;
}

// These interval coordinates are copied as raw float words.
inline unsigned int ReadCurveCoordinate(const float &coordinate)
{
    unsigned int bits;
    memcpy(&bits, &coordinate, sizeof(bits));
    return bits;
}

inline void WriteCurveCoordinate(float &coordinate, unsigned int bits)
{
    memcpy(&coordinate, &bits, sizeof(bits));
}

struct CurveVector : ZunVec3 {
    CurveVector() {}
    CurveVector(const ZunVec3 &other) { x = other.x; y = other.y; z = other.z; }
    CurveVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};

inline CurveVector operator*(const ZunVec3 &vector, float scale)
{
    return CurveVector(vector.x * scale, vector.y * scale, vector.z * scale);
}

inline CurveVector operator*(float scale, const ZunVec3 &vector)
{
    return vector * scale;
}

inline CurveVector operator+(const ZunVec3 &vector, const ZunVec3 &right)
{
    CurveVector result(vector.x + right.x, vector.y + right.y, vector.z + right.z);
    return result;
}

inline CurveVector operator-(const ZunVec3 &vector, const ZunVec3 &right)
{
    CurveVector result(vector.x - right.x, vector.y - right.y, vector.z - right.z);
    return result;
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

inline void ApplyCurveOffsetAxis(float &coordinate, double offset)
{
    coordinate = (float)(coordinate + offset);
}

static inline void PublishAdjustedCurveStart(EnemyShooterPosition &start, float &distance,
    const ZunVec3 &origin)
{
    const unsigned int newX = ReadCurveCoordinate(origin.x);
    const unsigned int newY = ReadCurveCoordinate(origin.y);
    WriteCurveCoordinate(start.x, newX);
    distance = 0.0f;
    const unsigned int newZ = ReadCurveCoordinate(origin.z);
    WriteCurveCoordinate(start.y, newY);
    WriteCurveCoordinate(start.z, newZ);
}

static __forceinline bool LoadCurveStart(Ow20LaserTwoVm &curve)
{
    memcpy(&curve.subs[0].position, &curve.state.start, sizeof(curve.subs[0].position));
    return (double)curve.state.distance != 0.0;
}
}

static inline void PublishDefaultInterval(float &end, ZunVec3 &origin, int &motion,
    unsigned int x, unsigned int y, unsigned int z)
{
    WriteCurveCoordinate(origin.x, x);
    end = 999999.0f;
    WriteCurveCoordinate(origin.y, y);
    motion = 0;
    WriteCurveCoordinate(origin.z, z);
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
    NotifyAnimationStop(&vm0);
    vm0.Update();
    MarkAnimationStopped(&vm0);
    const int color = state.color;
    vm0.flags = (vm0.flags & 0xE18FFFFFU) | 0x01800000U;
    AnmResource *resource = LaserAnimationResource();
    AnmVm &endpoint = vm1;
    endpoint.ResetForReuse();
    endpoint.unknown4CC[4] = 0x10;
    endpoint.unknown4CC[5] = 0x10;
    resource->BindVmScript(&endpoint, color + 0x38);
    NotifyAnimationStop(&vm1);
    vm1.Update();
    MarkAnimationStopped(&vm1);
    const int count = state.curveParameter;
    vm1.flags = (vm1.flags & 0xE1FFFFFFU) | 0x01000000U;
    vertices = malloc(count * 56);
    samples = static_cast<Ow20CurveSample *>(malloc(count * sizeof(Ow20CurveSample)));

    LfbLaserSub &motion = subs[0];
    if (LoadCurveStart(*this))
    {
        ZunVec3 offset;
        offset.SetPolarXY(state.angle, state.distance);
        ApplyCurveOffsetAxis(motion.position.x, offset.x);
        ApplyCurveOffsetAxis(motion.position.y, offset.y);
        PublishAdjustedCurveStart(state.start, state.distance, motion.position);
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
    LfbTimer &clock = timer3c;
    const int initialTick = (int)initialTime;
    clock.curF = initialTime;
    clock.cur = initialTick;
    clock.prev = initialTick - 1;

    if (const Ow20CurveInterval *head = state.BorrowedIntervals())
    {
        CopyCurveInterval(&intervals, head);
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
        intervals.speed = motion.speed;
        intervals.next = 0;
        intervals.angle = NormalizeAngle(motion.angle);
        intervals.direction.SetPolarXY(motion.angle, 1.0f);
        const unsigned int x = ReadCurveCoordinate(motion.position.x);
        intervals.direction.z = 0.0f;
        const unsigned int y = ReadCurveCoordinate(motion.position.y);
        intervals.start = 0.0f;
        const unsigned int z = ReadCurveCoordinate(motion.position.z);
        PublishDefaultInterval(intervals.end, intervals.origin, intervals.motion, x, y, z);
    }
    samples[0].velocity = motion.velocity;
    for (int i = 0; i < state.curveParameter; ++i)
    {
        Ow20CurveSample *sample = &samples[i];
        const float previousSpeed = sample[-1].speed;
        const float previousAngle = sample[-1].angle;
        const float time = timer3c.curF - i;
        intervals.SampleAt(&sample->position, &sample->speed, &sample->angle,
            &sample[-1].position, previousSpeed, previousAngle, time, i);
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
    struct StripProgress { int index; float u; };
    StripProgress progress = {0, 0.0f};
    CurveStripVertex *vertices = static_cast<CurveStripVertex *>(this->vertices);
    const Ow20CurveSample *sample = this->samples;
    int count = this->state.curveParameter;
    if (count > 0) do
    {
        vertices[0].color = 0xFFFFFFFFU;
        vertices[0].rhw = 1.0f;
        vertices[0].u = progress.u;
        vertices[0].v = this->vm0.textureRect[0][1];
        float blended0;
        if (progress.index == 0)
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
        vertices[1].u = progress.u;
        vertices[1].v = this->vm0.textureRect[1][1];
        float blended1;
        if (progress.index == 0)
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
        progress.u = (float)(1.0 / (count - 1) + progress.u);
        ++progress.index;
    } while (progress.index < count);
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
    time -= start;
    switch (motion)
    {
    case 0:
        *out = origin + direction * time * speed;
        *sampleSpeed = speed;
        *sampleAngle = angle;
        break;
    case 1:
        if (accelerationAngle < -990.0)
        {
            *out = origin + direction * (speed * 2.0f + time * acceleration) * (time + 1.0f) * 0.5f;
            *sampleSpeed = time * acceleration + speed;
            *sampleAngle = angle;
        }
        else
        {
            ZunVec3 point = origin;
            ZunVec3 velocity, change;
            velocity.z = 0.0f;
            change.z = 0.0f;
            velocity.SetPolarXY(angle, speed);
            change.SetPolarXY(accelerationAngle, acceleration);
            velocity += change;
            point += velocity * time;
            *out = point;
            *sampleSpeed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
            *sampleAngle = atan2f(velocity.y, velocity.x);
        }
        break;
    case 2:
    {
        ZunVec3 point = origin;
        ZunVec3 velocity;
        velocity.z = 0.0f;
        float heading = angle;
        float currentSpeed = speed;
        const int frames = (int)time;
        for (int i = 0; i < frames; ++i)
        {
            velocity.SetPolarXY(heading, currentSpeed);
            heading = NormalizeAngle((float)((double)heading + accelerationAngle));
            currentSpeed += acceleration;
            point += velocity;
        }
        velocity.SetPolarXY(heading, currentSpeed);
        point += (time - floorf(time)) * velocity;
        *out = point;
        *sampleSpeed = currentSpeed;
        *sampleAngle = heading;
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
    case 0:
        *out = *previous - direction * speed;
        *sampleSpeed = speed;
        *sampleAngle = angle;
        break;
    case 1:
        if (accelerationAngle < -990.0)
        {
            *out = *previous - direction * (previousSpeed - acceleration);
            *sampleSpeed = speed - acceleration;
            *sampleAngle = previousAngle;
        }
        else
        {
            ZunVec3 velocity, change;
            velocity.z = 0.0f;
            change.z = 0.0f;
            velocity.SetPolarXY(previousAngle, -previousSpeed);
            change.SetPolarXY(accelerationAngle, -acceleration);
            velocity += change;
            *out = *previous + velocity;
            *sampleSpeed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
            *sampleAngle = atan2f(velocity.y, velocity.x);
        }
        break;
    case 2:
    {
        ZunVec3 velocity;
        velocity.z = 0.0f;
        velocity.SetPolarXY(previousAngle, previousSpeed);
        *out = *previous - velocity * (time - floorf(time));
        *sampleSpeed = previousSpeed - acceleration;
        *sampleAngle = NormalizeAngle((float)((double)previousAngle - accelerationAngle));
        velocity.SetPolarXY(*sampleAngle, *sampleSpeed);
        *out = *out - velocity * (1.0f - time + floorf(time));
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

// Slot 8 of the laser vtable with its real argument types.
struct CurveCancelSlots {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual int CancelInBox(const ZunVec3 *center, const ZunVec3 *extent, float angle, int, int skipProtected);
};

inline float ScaleFrames(const float &speed, const float &frames)
{
    return speed * frames;
}

inline void AddFrames(LfbTimer &timer, float frames)
{
    timer.prev = timer.cur;
    float *speed = timer.scale;
    if (*speed > (double)0.99f && *speed < 1.01f)
        timer.curF += frames;
    else
        timer.curF += ScaleFrames(*speed, frames);
    timer.cur = (int)timer.curF;
}

inline void CountUp(LfbTimer &timer)
{
    timer.prev = timer.cur;
    float *speed = timer.scale;
    if (*speed > (double)0.99f && *speed < 1.01f)
    {
        ++timer.cur;
        timer.curF += 1.0f;
    }
    else
    {
        timer.curF += *speed;
        timer.cur = (int)timer.curF;
    }
}

inline bool IsOutsidePlayfield(const ZunVec3 &point, float halfWidth, float halfHeight)
{
    return point.x + halfWidth <= -192.0 || point.x - halfWidth >= 192.0 ||
        point.y + halfHeight <= 0.0 || point.y - halfHeight >= 448.0;
}
}

// 0x004304F0: pick the interval that owns time, then select the sampler.
inline void Ow20CurveInterval::SampleAt(ZunVec3 *point, float *speed, float *angle, const ZunVec3 *previous, float previousSpeed, float previousAngle, float time, int havePrevious) const
{
    for (const Ow20CurveInterval *interval = this; interval != 0; interval = interval->next)
    {
        if (interval->start <= time && time < interval->end)
        {
            if (havePrevious == 0)
                interval->Sample(point, speed, angle, time);
            else
                interval->SampleFromPrevious(previous, point, speed, angle, previousSpeed, previousAngle, time);
            break;
        }
    }
}

// 0x0042F7F0: run pending EX steps, update the trail, and test its segments.
int Ow20LaserTwoVm::Slot04()
{
    unsigned int &active = *reinterpret_cast<unsigned int *>(pad598);
    LaserDataInf &dispatch = reinterpret_cast<LaserDataInf &>(*this);
    int rescan;
    do
    {
        dispatch.Slot01();
        if (active == 0)
            break;
        rescan = 0;
        if (active & 1U) rescan += dispatch.Slot13();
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
        if (active & 0x100U) rescan += dispatch.Slot23();
        if (active & 0x80000000U)
        {
            if (subs[5].timer.cur <= 0)
            {
                active ^= 0x80000000U;
                ++rescan;
            }
            else
                AddFrames(subs[5].timer, -1.0f);
        }
        if (f5b4 != 0)
            --f5b4;
    } while (rescan != 0);

    Ow20CurveSample *curve = samples;
    int havePrevious = 0;
    int i;
    for (i = 0; i < state.curveParameter; ++i)
    {
        if (timer3c.curF - i >= 0.0f)
        {
            // The standalone sampler ignores the previous sample.
            intervals.SampleAt(&curve[i].position, &curve[i].speed, &curve[i].angle, &curve[i - 1].position, curve[i - 1].speed, curve[i - 1].angle, timer3c.curF - i, havePrevious);
            havePrevious = 1;
        }
        else
        {
            curve[i].position = reinterpret_cast<const ZunVec3 &>(state.start);
            curve[i].velocity = reinterpret_cast<const ZunVec3 &>(scriptMotionDefaults);
            curve[i].angle = state.angle;
            curve[i].speed = state.speed;
        }
    }

    ZunVec3 center;
    float distance;
    int grazed;
    Ow20CurveSample *sample = samples;
    if (timer5a0.cur <= 0 && !(active & 0x100U))
    {
        for (i = 0; i < state.curveParameter; ++i, ++sample)
        {
            center.SetPolarXY(subs[0].angle, subs[0].length);
            center += subs[0].position;
            if (!IsOutsidePlayfield(sample->position, subs[0].width, subs[0].width))
                goto visible;
        }
        return 1;
    }
    else
    {
        AddFrames(timer5a0, -1.0f);
    }

visible:
    distance = 0.0f;
    sample = samples;
    grazed = 0;
    for (i = 0; i < state.curveParameter - 1; ++i, ++sample)
    {
        const float half = (float)(sample->speed * 0.5);
        center.SetPolarXY(sample->angle, half);
        center += sample->position;
        distance += sample->speed;
        if (distance >= 16.0f)
        {
            const int result = g_EnemyFramePlayer->CollideBox(reinterpret_cast<const CoreFloat3 *>(&center),
                sample->angle, (float)(subs[0].width * 0.5), sample->speed);
            if (result == 1)
            {
                const ZunVec3 extent = {32.0f, 32.0f, 0.0f};
                reinterpret_cast<CurveCancelSlots *>(this)->CancelInBox(&g_EnemyFramePlayer->position, &extent, 0.0f, 0, 1);
            }
            else if (result == 2 && !grazed && timer28.cur % 3 == 0)
            {
                grazed = 1;
            }
        }
    }
    vm1.Update();
    CountUp(timer28);
    CountUp(timer3c);
    return 0;
}

namespace {
// The turn command treats the width/speed words and unknown28 of sub 4
// as integer operands and state, not as geometric floats.
struct CurveTurnOperands {
    int first, second, progress, mode;
};
static_assert(sizeof(CurveTurnOperands) == 0x10, "curve turn operand extent");
static_assert(offsetof(LfbLaserSub, width) == 0x20 &&
    offsetof(LfbLaserSub, speed) == 0x24 && offsetof(LfbLaserSub, unknown28) == 0x28,
    "curve turn operand layout");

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
        const unsigned int &type = command.type;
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
                double end = command.operand[1];
                end += command.operand[0];
                interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode(
                    interval->end = (float)end));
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
                double end = command.operand[1];
                end += command.operand[0];
                interval = reinterpret_cast<Ow20CurveInterval *>(curve->AppendNode(
                    interval->end = (float)end));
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
        {
            active |= type;
            subs[4].position.y = command.r;
            subs[4].position.x = command.s > -999.0 ? command.s : subs[0].speed;
            SetUpdateTimerCurrent(reinterpret_cast<ZunTimer *>(&subs[3].timer), 0);
            CurveTurnOperands &turn = reinterpret_cast<CurveTurnOperands &>(subs[4].width);
            turn.first = command.operand[0];
            turn.second = command.operand[1];
            turn.progress = 0;
            const int mode = command.operand[2];
            ++commandIndex594;
            turn.mode = mode;
            break;
        }
        case 0x40:
            if (command.operand[0] > 0)
            {
                active |= type;
                // Zero is an explicit bounce speed, not the inherited-speed sentinel.
                if (command.r >= 0.0f)
                    subs[5].position.x = command.r;
                else
                    subs[5].position.x = subs[0].speed;
                --command.operand[0];
                StoreCurveWord(subs[5].speed, command.operand[0]);
                StoreCurveWord(subs[5].width, 0);
                const int mask = command.operand[1];
                ++commandIndex594;
                *reinterpret_cast<int *>(&subs[5].unknown28[0]) = mask;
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
            StoreCurveWord(subs[12].width, command.operand[1]);
            ++commandIndex594;
            break;
        case 0x200:
        {
            const int bulletType = command.operand[0];
            AnmResource *resource = reinterpret_cast<BulletPoolFrame *>(g_EnemyBulletManager)->resource;
            const int script = g_BulletLaunchTypes[bulletType].mainScript + command.operand[1];
            AnmVm &vm = vm0;
            vm.ResetForReuse();
            vm.unknown4CC[4] = 16;
            vm.unknown4CC[5] = 16;
            resource->BindVmScript(&vm, script);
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
            shooter.position.x += subs[0].position.x;
            const unsigned int packed = command.operand[0];
            const unsigned int cancelBits = packed & 0x80000000U;
            int cancel;
            memcpy(&cancel, &cancelBits, sizeof(cancel));
            const unsigned char *lanes = reinterpret_cast<const unsigned char *>(&command.operand[0]);
            const unsigned int bulletType = lanes[2];
            shooter.position.y += subs[0].position.y;
            shooter.aimMode = (unsigned short)((packed >> 24) & 0x7F);
            const unsigned int color = lanes[1];
            shooter.position.z = 0.0f;
            shooter.type = bulletType;
            shooter.speed1 = command.r;
            shooter.ways = (short)command.operand[1];
            shooter.speed2 = command.s;
            ++commandIndex594;
            shooter.color = color;
            const EnemyShooterCommand &lookahead = *(&command + 1);
            unsigned int flags;
            memcpy(&flags, &lookahead.operand[1], sizeof(flags));
            shooter.angle1 = lookahead.r;
            shooter.field378 = packed & 0xFF;
            shooter.angle2 = lookahead.s;
            shooter.flags36C = flags;
            shooter.layers = (short)lookahead.operand[0];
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
