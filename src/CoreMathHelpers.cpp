#include "CoreMathHelpers.hpp"

#include "ZunMath.hpp"
#include <math.h>
#include <stddef.h>
#include <string.h>

unsigned int CoreRng::NextU32()
{
    if ((g_CoreRuntimeFlags & 0x8000) != 0)
    {
        EnterCriticalSection(&g_CoreRngLock);
        ++g_CoreRngLockDepth;
    }

    unsigned short s0 = (unsigned short)((seed ^ 0x9630) - 0x6553);
    callCount += 2;
    unsigned short s1 = (unsigned short)((s0 >> 14) + (s0 << 2));
    unsigned short s2 = (unsigned short)((s1 ^ 0x9630) - 0x6553);
    seed = (unsigned short)((s2 >> 14) + (s2 << 2));

    if ((g_CoreRuntimeFlags & 0x8000) != 0)
    {
        LeaveCriticalSection(&g_CoreRngLock);
        --g_CoreRngLockDepth;
    }

    return ((unsigned int)s0 << 16) | (unsigned int)s2;
}

unsigned int CoreRng::NextU32Skip2()
{
    unsigned short parts[4];
    parts[0] = GetU16();
    parts[1] = GetU16();
    parts[2] = GetU16();
    parts[3] = GetU16();
    return *(unsigned int *)parts;
}

void CoreFloat2::RotateFrom(const CoreFloat2 *in, float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    float nx = in->x * c - in->y * s;
    y = in->x * s + in->y * c;
    x = nx;
}

void CoreTimer::ClearFlag0()
{
    flags &= ~1U;
}

void CoreTimer::ResetScale()
{
    if (scale != NULL)
    {
        --scale->refCount;
    }
    scale = &g_CoreDefaultTimeScale;
}

int CoreTimer::Advance()
{
    previous = current;
    if (scale->scale > (double)0.99f && scale->scale < 1.01f)
    {
        ++current;
        subFrame = (float)(subFrame + 1.0);
    }
    else
    {
        subFrame = scale->scale + subFrame;
        current = (int)subFrame;
    }
    return current;
}

float CoreTimer::GetScale()
{
    return scale->scale;
}

const char *CoreReadLineSjis(char *dst, const char *src, int maxLen)
{
    memset(dst, 0, maxLen);
    char *out = dst;
    while (*src != '\n' && *src != '\r' && maxLen != 0)
    {
        *out++ = *src;
        unsigned char c = (unsigned char)*src;
        if ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC))
        {
            ++src;
            --maxLen;
            *out++ = *src;
        }
        ++src;
        --maxLen;
    }
    while (*src == '\n' || *src == '\r')
    {
        ++src;
    }
    return src;
}

unsigned char CoreChecksumBytes(unsigned int len, const unsigned char *buf)
{
    unsigned char sum = 0;
    while (len != 0)
    {
        sum += *buf;
        ++buf;
        --len;
    }
    return sum;
}

unsigned short CoreChecksumWords(const unsigned short *buf, int byteLen)
{
    byteLen -= byteLen & 1;
    unsigned short sum = 0;
    while (byteLen > 0)
    {
        sum += *buf;
        ++buf;
        byteLen -= 2;
    }
    return sum;
}

unsigned int CoreChecksumDwords(const unsigned int *buf, int byteLen)
{
    byteLen -= byteLen & 3;
    unsigned int sum = 0;
    while (byteLen > 0)
    {
        sum += *buf;
        ++buf;
        byteLen -= 4;
    }
    return sum;
}

void CoreMotionState::UpdateVelocity()
{
    if ((flags & 1) == 0)
    {
        float spd = speed * g_CoreDefaultTimeScale.scale;
        ((CoreFloat2 *)&vel)->FromPolar(angle, spd);
        vel.z = 0.0f;
    }
    else
    {
        radius += radiusVel * g_CoreDefaultTimeScale.scale;
        float a = angle + speed * g_CoreDefaultTimeScale.scale;
        angle = CoreNormalizeAngle(CoreNormalizeAngle(a));
    }
}

static __forceinline void QuantizePoint(CoreFloat3 &point)
{
    point.x = floorf(point.x * 100.0f) / 100.0f;
    point.y = floorf(point.y * 100.0f) / 100.0f;
}
// The polar helper fills x and y; z is added by the callers below.
struct MotionOffset : CoreFloat2 {
    float z;
};
struct MotionVector : CoreFloat3 {
    MotionVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};
static inline MotionVector operator+(const CoreFloat3 &left, const MotionOffset &right)
{
    return MotionVector(left.x + right.x, left.y + right.y, left.z + right.z);
}
void CoreMotionState::StepPosition()
{
    if ((flags & 1) == 0)
    {
        const ZunVec3 &velocity = reinterpret_cast<const ZunVec3 &>(vel);
        reinterpret_cast<ZunVec3 &>(pos) += velocity;
        QuantizePoint(pos);
        return;
    }

    MotionOffset offset;
    if ((flags & 2) == 0)
    {
        offset.FromPolar(angle, radius);
    }
    else
    {
        CoreFloat2 local;
        local.FromPolar(CoreNormalizeAngle(CoreNormalizeAngle(CoreShortestAngleDiff(angle, ellipseAngle))), radius);
        local.x *= ellipseScaleY;
        float ea = ellipseAngle;
        float s = sinf(ea);
        float c = cosf(ea);
        offset.y = local.x * s + local.y * c;
        offset.x = local.x * c - local.y * s;
    }

    offset.z = 0.0f;
    pos = vel + offset;
    QuantizePosition();
}

void CoreMotionState::ApplyPosition()
{
    if ((flags & 1) == 0)
    {
        QuantizePoint(pos);
        return;
    }

    MotionOffset offset;
    if ((flags & 2) == 0)
    {
        offset.FromPolar(angle, radius);
    }
    else
    {
        CoreFloat2 local;
        local.FromPolar(CoreNormalizeAngle(CoreNormalizeAngle(CoreShortestAngleDiff(angle, ellipseAngle))), radius);
        local.x *= ellipseScaleY;
        float ea = ellipseAngle;
        float s = sinf(ea);
        float c = cosf(ea);
        offset.y = local.x * s + local.y * c;
        offset.x = local.x * c - local.y * s;
    }

    offset.z = 0.0f;
    pos = vel + offset;
    QuantizePosition();
}

void CoreMotionState::QuantizePosition()
{
    pos.x = (float)((float)floor((double)(float)(pos.x * 100.0)) / 100.0);
    pos.y = (float)((float)floor((double)(float)(pos.y * 100.0)) / 100.0);
}
