#include "MenuCursorOperators.hpp"

namespace th128 {
int MenuCursorOperators::operator+=(int delta)
{
    return Move(delta);
}

int MenuCursorOperators::operator-=(int delta)
{
    return Move(-delta);
}

int MenuCursorOperators::operator==(int current) const
{
    return value == current;
}

int MenuCursorOperators::operator!=(int current) const
{
    return value != current;
}

int MenuCursorOperators::operator<(int current) const
{
    return value < current;
}
}
