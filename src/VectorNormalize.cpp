#include "VectorNormalize.hpp"

extern "C" __declspec(dllimport) NormalizedVector3 *__stdcall
D3DXVec3Normalize(NormalizedVector3 *out, const NormalizedVector3 *in);

void __stdcall NormalizeScaledVector(NormalizedVector3 *out,
    const NormalizedVector3 *in, float scale)
{
    D3DXVec3Normalize(out, in);
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}
