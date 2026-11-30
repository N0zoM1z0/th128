#include "GuiScreenPosition.hpp"

namespace th128 {

ZunVec3 GuiGamePosition::ToScreen() const {
    ZunVec3 result;
    result.x = x + 128.0 + 192.0;
    result.y = y + 16.0;
    result.z = z;
    return result;
}

} // namespace th128
