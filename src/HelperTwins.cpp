#include "HelperTwins.hpp"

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
