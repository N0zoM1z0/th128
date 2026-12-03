#include "ZunMath.hpp"

namespace th128 {
ZunVec3 *CrossProduct(ZunVec3 *out, const ZunVec3 *a, const ZunVec3 *b);
}

extern "C" ZunVec3 *__stdcall VectorCrossProbe(ZunVec3 *out, const ZunVec3 *a, const ZunVec3 *b)
{
    return th128::CrossProduct(out, a, b);
}
