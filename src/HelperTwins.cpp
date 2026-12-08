#include "HelperTwins.hpp"

#include <math.h>

extern "C" __declspec(dllimport) ZunVec3 *__stdcall
D3DXVec3Normalize(ZunVec3 *out, const ZunVec3 *in);

namespace th128 {
void __stdcall TwinNormalizeScaled(ZunVec3 *out, const ZunVec3 *in, float scale)
{
    D3DXVec3Normalize(out, in);
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

float TwinDistanceSq(const ZunVec2 *a, const ZunVec2 *b)
{
    return (a->x - b->x) * (a->x - b->x) +
           (a->y - b->y) * (a->y - b->y);
}

ZunVec2 *__stdcall TwinVec2Sub(ZunVec2 *out, const ZunVec2 *a, const ZunVec2 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    return out;
}

TwinVec2Value TwinVec2Value::operator+(const TwinVec2Value &other) const
{
    return TwinVec2Value(x + other.x, y + other.y);
}

void TwinInterpVec3::SetEnd(const ZunVec3 &value)
{
    end = value;
}

float TwinInterpVec3::StartAngle() const
{
    double angle = atan2((double)start.y, (double)start.x);
    return (float)angle;
}

float TwinInterpVec3::EndAngle() const
{
    double angle = atan2((double)end.y, (double)end.x);
    return (float)angle;
}

float TwinInterpVec3::EndLength() const
{
    float lengthSq = end.x * end.x + end.y * end.y;
    double value = lengthSq;
    double length = sqrt(value);
    return (float)length;
}

float TwinHeadingA::Heading() const
{
    double angle = atan2((double)v.y, (double)v.x);
    return (float)angle;
}

float TwinHeadingB::Heading() const
{
    double angle = atan2((double)v.y, (double)v.x);
    return (float)angle;
}

float TwinHeadingC::Heading() const
{
    double angle = atan2((double)v.y, (double)v.x);
    return (float)angle;
}

float TwinPointA::HeadingTo(const TwinPointA &target) const
{
    float dy = target.v.y - v.y;
    float dx = target.v.x - v.x;
    double angle = atan2((double)dy, (double)dx);
    return (float)angle;
}

float TwinPointB::HeadingTo(const TwinPointB &target) const
{
    float dy = target.v.y - v.y;
    float dx = target.v.x - v.x;
    double angle = atan2((double)dy, (double)dx);
    return (float)angle;
}

TwinFloatCell &TwinFloatCell::operator=(const TwinFloatCell &other)
{
    value = other.value;
    return *this;
}

void __stdcall TwinAccumulateColor8888(unsigned int *sums, const TwinPixel8888 *pixel,
    unsigned int *count)
{
    if (pixel->alpha != 0) {
        sums[0] += pixel->red;
        sums[1] += pixel->green;
        sums[2] += pixel->blue;
        ++*count;
    }
}
}
