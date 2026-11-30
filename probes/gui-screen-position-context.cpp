#include "../src/GuiScreenPosition.hpp"

extern "C" ZunVec3 __stdcall GuiScreenPositionProbe(
    const th128::GuiGamePosition *position) {
    return position->ToScreen();
}
