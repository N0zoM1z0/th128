#include "PlayerOptionPairCopy.hpp"
namespace th128 {
PlayerOptionPairCopy PlayerOptionPairCopy::operator=(const PlayerOptionPairCopy &other)
{
    x = other.x;
    y = other.y;
    return *this;
}

PlayerOptionPairCopy PlayerOptionPairCopy::operator+=(const PlayerOptionPairCopy &other)
{
    x += other.x;
    y += other.y;
    return *this;
}

PlayerOptionPairCopy PlayerOptionPairCopy::operator-(const PlayerOptionPairCopy &other) const
{
    PlayerOptionPairCopy result = { x - other.x, y - other.y };
    return result;
}

PlayerOptionPairCopy PlayerOptionPairCopy::operator*(int scale) const
{
    PlayerOptionPairCopy result = { x * scale, y * scale };
    return result;
}

PlayerOptionPairCopy PlayerOptionPairCopy::UnscalePercent() const
{
    PlayerOptionPairCopy result = { x / 100, y / 100 };
    return result;
}

PlayerOptionPairCopy PlayerOptionPairCopy::operator+(const PlayerOptionPairCopy &other) const
{
    PlayerOptionPairCopy result = { x + other.x, y + other.y };
    return result;
}
}
