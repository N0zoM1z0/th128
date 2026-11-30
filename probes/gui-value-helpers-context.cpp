#include "../src/GuiValueHelpers.hpp"

extern "C" float __stdcall GuiValueHelpersProbe(
    th128::GuiPoint2D *point, const th128::GuiPoint2D *other, int *rounded) {
    *rounded = th128::GetGuiRoundedValue();
    return point->DistanceSquared(other);
}
