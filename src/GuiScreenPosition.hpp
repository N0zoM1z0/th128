#pragma once

#include "ZunMath.hpp"

namespace th128 {

struct GuiGamePosition {
    float x, y, z;

    ZunVec3 ToScreen() const;
};

} // namespace th128
