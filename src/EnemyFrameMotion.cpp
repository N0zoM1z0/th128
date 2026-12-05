#include "EnemyFrame.hpp"

namespace th128 {
namespace {
inline void SumPosition(CoreFloat3 &out, const CoreFloat3 &lhs, const CoreFloat3 &rhs) {
    out.x = lhs.x + rhs.x;
    out.y = lhs.y + rhs.y;
    out.z = lhs.z + rhs.z;
}

inline void PositionDifference(CoreFloat3 &out, const CoreFloat3 &lhs, const CoreFloat3 &rhs) {
    const CoreFloat3 delta = {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
    out = delta;
}
} // namespace

__declspec(noinline) void EnemyFrameData::ComposePosition() {
    CoreFloat3 sum;
    SumPosition(sum, relative.pos, absolute.pos);
    PositionDifference(current.vel, sum, current.pos);
    current.StepPosition();
    if (flags & 0x40000U) {
        const double halfWidth = (double)boundsWidth * 0.5;
        if ((double)current.pos.x < (double)boundsCenterX - halfWidth)
            current.pos.x = (float)((double)boundsCenterX - halfWidth);
        else if ((double)current.pos.x > (double)boundsCenterX + halfWidth)
            current.pos.x = (float)((double)boundsCenterX + halfWidth);
        const double halfHeight = (double)boundsHeight * 0.5;
        if ((double)current.pos.y < (double)boundsCenterY - halfHeight)
            current.pos.y = (float)((double)boundsCenterY - halfHeight);
        else if ((double)current.pos.y > (double)boundsCenterY + halfHeight)
            current.pos.y = (float)((double)boundsCenterY + halfHeight);
        PositionDifference(relative.pos, current.pos, absolute.pos);
    }
}
} // namespace th128
