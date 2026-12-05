#include "StageValueHelpers.hpp"

namespace th128 {
void __stdcall SetStageValueTimer(int value) {
    StageValueOwner *owner = g_StageValueOwner;
    owner->timer.Initialize();
    owner->timer.current = value;
    owner->timer.previous = value - 1;
    owner->timer.currentF = (float)value;
}
}

namespace th128 {
inline StageScreenPoint &ScreenPointCache() {
    static StageScreenPoint point;
    return point;
}

StageScreenPoint *GetStageScreenPoint(const ZunVec3 *position) {
    StageScreenPoint &point = ScreenPointCache();
    point.x = position->x + 128.0 + 192.0;
    point.y = position->y + 16.0;
    point.z = position->z;
    return &point;
}
}
