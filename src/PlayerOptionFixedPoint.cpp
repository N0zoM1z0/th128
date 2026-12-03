#include "PlayerOptionFixedPoint.hpp"

namespace th128 {
void ToFixedOptionPosition(PlayerOptionFixedPosition &out, const PlayerOptionFloatPosition &position)
{
    out.x = (int)(position.x * 128.0);
    out.y = (int)(position.y * 128.0);
}
}
