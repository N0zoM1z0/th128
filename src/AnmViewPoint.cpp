#include "AnmViewPoint.hpp"
namespace {
template <typename Point>
inline void SetRotatedPoint(Point *out, float x, float y,
    float sine, float cosine, float centerX, float centerY)
{
    out->x = x * cosine - y * sine + centerX;
    out->y = x * sine + y * cosine + centerY;
}
}
void __stdcall SetRotatedAnmViewPoint(ZunVec2 *out, float x, float y,
    float sine, float cosine, float centerX, float centerY)
{
    SetRotatedPoint(out, x, y, sine, cosine, centerX, centerY);
}
void __stdcall SetRotatedAnmViewPoint(ZunVec3 *out, float x, float y,
    float sine, float cosine, float centerX, float centerY)
{
    SetRotatedPoint(out, x, y, sine, cosine, centerX, centerY);
}
