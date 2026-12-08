#include "../src/HelperTwins.hpp"
extern "C" float __stdcall HelperTwinsProbe(ZunVec3 *out, const ZunVec3 *in, float scale,
    ZunVec2 *v2, const ZunVec2 *a, const ZunVec2 *b, th128::TwinInterpVec3 *interp,
    unsigned int *sums, const th128::TwinPixel8888 *pixel, unsigned int *count)
{
    th128::TwinNormalizeScaled(out, in, scale);
    th128::TwinVec2Sub(v2, a, b);
    th128::TwinVec2Value va(a->x, a->y), vb(b->y, b->x);
    th128::TwinVec2Value vc = va + vb;
    v2->x = vc.x; v2->y = vc.y;
    interp->SetEnd(*in);
    th128::TwinAccumulateColor8888(sums, pixel, count);
    th128::TwinAccumulateColor8888(sums, pixel + 1, count);
    return th128::TwinDistanceSq(a, b) + out->x;
}
