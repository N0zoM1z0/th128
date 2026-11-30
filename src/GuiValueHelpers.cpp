#include "GuiValueHelpers.hpp"
#include "ReplayInitBatch.hpp"

namespace th128 {

float GuiPoint2D::DistanceSquared(const GuiPoint2D *other) {
    return (x - other->x) * (x - other->x) +
        (y - other->y) * (y - other->y);
}

int GetGuiRoundedValue() {
    int value = g_RibGameState.field1c / 100;
    return value - value % 10;
}

} // namespace th128
