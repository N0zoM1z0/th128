#include "../src/VectorNormalize.hpp"

extern "C" float __stdcall VectorNormalizeProbe(NormalizedVector3 *out,
    const NormalizedVector3 *in, float scale)
{
    NormalizeScaledVector(out, in, scale);
    return out->x;
}
