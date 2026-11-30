#pragma once

namespace th128 {

struct GuiPoint2D {
    float x;
    float y;

    float DistanceSquared(const GuiPoint2D *other);
};

int GetGuiRoundedValue();

} // namespace th128
