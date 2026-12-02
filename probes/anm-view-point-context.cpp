#include "../src/AnmViewPoint.hpp"
extern "C" void __stdcall AnmViewPointProbe(ZunVec2 *out2, ZunVec3 *out3,
    float x, float y, float sine, float cosine, float centerX, float centerY)
{
    SetRotatedAnmViewPoint(out2, x, y, sine, cosine, centerX, centerY);
    SetRotatedAnmViewPoint(out3, x, y, sine, cosine, centerX, centerY);
}
