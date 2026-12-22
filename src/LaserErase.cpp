#include "LaserErase.hpp"

namespace th128 {
int LaserEraseView::Erase(int, int) { return 0; }

namespace {
// Effect cursor of the beam: the first sample and the 16-pixel stride. Separate
// locals: wrapping them in one aggregate aligns the frame.
__forceinline void StartBeamWalk(ZunVec3 &step, ZunVec3 &point,
    const LaserEraseView &laser, float distance) {
    step.SetPolarXY(laser.angle, distance);
    step.z = 0.0f;
    const CoreFloat3 first = {step.x + laser.position.x,
        step.y + laser.position.y, laser.position.z + step.z};
    point = reinterpret_cast<const ZunVec3 &>(first);
    step += step;
}

inline bool IsOnPlayfield(const ZunVec3 &point, float halfWidth, float halfHeight) {
    if (point.x + halfWidth <= -192.0 || point.x - halfWidth >= 192.0)
        return false;
    if (point.y + halfHeight <= 0.0 || point.y - halfHeight >= 448.0)
        return false;
    return true;
}

__forceinline void SpawnEraseEffect(int color, const ZunVec3 &point) {
    g_LaserEffectOwner->animations->Create(23, color * 2 + 4,
        reinterpret_cast<const CoreFloat3 *>(&point));
}
}

int LaserLineErase::Erase(int, int skipProtected) {
    if (skipProtected != 0 && protection != 0)
        return 0;
    float distance = 8.0f;
    int count = 0;
    ZunVec3 step, point;
    StartBeamWalk(step, point, *this, distance);
    while (distance + 8.0 < length) {
        ++count;
        SpawnEraseEffect(color, point);
        point += step;
        distance = static_cast<float>(distance + 16.0);
    }
    state = 1;
    return count;
}

int LaserInfiniteErase::Erase(int, int skipProtected) {
    if (skipProtected != 0 && protection != 0)
        return 0;
    float distance = 8.0f;
    int count = 0;
    ZunVec3 step, point;
    StartBeamWalk(step, point, *this, distance);
    while (distance + 8.0 < length) {
        ++count;
        if (IsOnPlayfield(point, 16.0f, 16.0f))
            SpawnEraseEffect(color, point);
        point += step;
        distance = static_cast<float>(distance + 16.0);
    }
    state = 1;
    return count;
}
}
