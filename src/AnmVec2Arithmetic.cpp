#include "AnmVec2Arithmetic.hpp"

namespace th128 {

AnmVec2Value AnmVec2Value::operator+(const AnmVec2Value &other) const
{
    return AnmVec2Value(x + other.x, y + other.y);
}

} // namespace th128
