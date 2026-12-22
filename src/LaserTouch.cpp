#include "LaserSlots.hpp"
#include <math.h>

namespace th128 {
int LaserHitView::Touches(const ZunVec3 *, float) { return 0; }

namespace {
// Working vector in the laser's frame; z is never read.
struct BeamPoint {
    float x, y, z;
    BeamPoint() {}
    BeamPoint(float px, float py) : x(px), y(py) {}
};

__forceinline void RotateBeamPoint(BeamPoint *out, const BeamPoint *in, float angle) {
    const float sine = sinf(angle);
    const float cosine = cosf(angle);
    out->y = in->x * sine + in->y * cosine;
    out->x = in->x * cosine - in->y * sine;
}

// Rotate the circle centre into the laser's frame and test its bounding box
// against the beam rectangle. Returns 2 for a touch.
__forceinline int TouchBeam(const LaserHitView &laser, const ZunVec3 *center, float radius) {
    const BeamPoint relative(center->x - laser.position.x, center->y - laser.position.y);
    BeamPoint point;
    RotateBeamPoint(&point, &relative, -laser.angle);
    BeamPoint low(point.x - radius, point.y - radius);
    point.x += radius;
    point.y += radius;
    if (low.x > laser.length || low.y > laser.width * 0.5 || point.x < 0.0f ||
        point.y < -laser.width * 0.5)
        return 0;
    return 2;
}
}

int LaserLineTouch::Touches(const ZunVec3 *center, float radius) {
    return TouchBeam(*this, center, radius);
}
int LaserCurveTouch::Touches(const ZunVec3 *center, float radius) {
    return TouchBeam(*this, center, radius);
}
int LaserInfiniteTouch::Touches(const ZunVec3 *center, float radius) {
    return TouchBeam(*this, center, radius);
}
}
