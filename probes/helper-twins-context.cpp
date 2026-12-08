#include "../src/HelperTwins.hpp"
// Each angle getter is called from its own function reached only through a
// pointer: a caller whose stack is known to be 8-aligned lets VC10 LTCG drop
// the getter's own dynamic alignment, which the uncalled originals keep.
static float ProbeStartAngle(const th128::TwinInterpVec3 *interp)
{
    return interp->StartAngle();
}
static float ProbeEndAngle(const th128::TwinInterpVec3 *interp)
{
    return interp->EndAngle();
}
static float ProbeHeadingA(const void *v) { return static_cast<const th128::TwinHeadingA *>(v)->Heading(); }
static float ProbeHeadingB(const void *v) { return static_cast<const th128::TwinHeadingB *>(v)->Heading(); }
static float ProbeHeadingC(const void *v) { return static_cast<const th128::TwinHeadingC *>(v)->Heading(); }
static float ProbeEndLength(const void *v) { return static_cast<const th128::TwinInterpVec3 *>(v)->EndLength(); }
static float ProbePointA(const void *v) { const th128::TwinPointA *p = static_cast<const th128::TwinPointA *>(v); return p->HeadingTo(p[1]); }
static float ProbePointB(const void *v) { const th128::TwinPointB *p = static_cast<const th128::TwinPointB *>(v); return p->HeadingTo(p[1]); }
float (*g_ProbeHeadings[6])(const void *) = { &ProbeHeadingA, &ProbeHeadingB, &ProbeHeadingC, &ProbeEndLength, &ProbePointA, &ProbePointB };
float (*g_ProbeStartAngle)(const th128::TwinInterpVec3 *) = &ProbeStartAngle;
float (*g_ProbeEndAngle)(const th128::TwinInterpVec3 *) = &ProbeEndAngle;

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
    float angles = g_ProbeStartAngle(interp);
    float endAngle = g_ProbeEndAngle(interp);
    for (int i = 0; i < 6; ++i)
        endAngle += g_ProbeHeadings[i](a);
    *reinterpret_cast<th128::TwinFloatCell *>(&out->z) = *reinterpret_cast<const th128::TwinFloatCell *>(&v2->x);
    th128::TwinAccumulateColor8888(sums, pixel, count);
    th128::TwinAccumulateColor8888(sums, pixel + 1, count);
    return th128::TwinDistanceSq(a, b) + out->x + angles + endAngle;
}
