// Both hit tests are reached through volatile pointers to keep their ABI.
#include "../src/GeometryHits.hpp"
typedef int (__stdcall *SegmentRectFn)(float, float, float, float, float, float, float, float, float);
SegmentRectFn volatile g_SegmentRectProbe;
volatile float g_GeometryInput[9];
float g_GeometryPoint[8];
extern "C" int __stdcall GeometryHitsProbe()
{
    g_SegmentRectProbe = th128::HitTestRotatedRectSegment;
    // The crossing helper's only game caller keeps both results in locals.
    float crossing[2];
    int crossed = th128::IntersectSegments(g_GeometryInput[0], g_GeometryInput[1], g_GeometryInput[2],
        g_GeometryInput[3], g_GeometryInput[4], g_GeometryInput[5], g_GeometryInput[6],
        g_GeometryInput[7], &crossing[0], &crossing[1]);
    g_GeometryPoint[0] = crossing[0];
    g_GeometryPoint[1] = crossing[1];
    return crossed + g_SegmentRectProbe(g_GeometryInput[0], g_GeometryInput[1], g_GeometryInput[2],
        g_GeometryInput[3], g_GeometryInput[4], g_GeometryInput[5], g_GeometryInput[6],
        g_GeometryInput[7], g_GeometryInput[8]);
}
