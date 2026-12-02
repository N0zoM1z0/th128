#include "PlayerOptionPairCopy.hpp"
namespace th128 {
PlayerOptionPairCopy PlayerOptionPairCopy::operator=(const PlayerOptionPairCopy &other)
{
    x = other.x;
    y = other.y;
    return *this;
}
}
