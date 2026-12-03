#include "ZunMath.hpp"

namespace th128 {

ZunVec3 *CrossProduct(ZunVec3 *out, const ZunVec3 *a, const ZunVec3 *b)
{
    ZunVec3 cross;
    cross.x = a->y * b->z - a->z * b->y;
    cross.y = a->z * b->x - a->x * b->z;
    cross.z = a->x * b->y - a->y * b->x;
    *out = cross;
    return out;
}
}
