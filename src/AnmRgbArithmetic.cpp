#include "AnmRgbArithmetic.hpp"

namespace th128 {

AnmRgbValue __stdcall SubtractAnmRgb(const AnmRgbValue &a, const AnmRgbValue &b)
{
    return AnmRgbValue(a.r - b.r, a.g - b.g, a.b - b.b);
}

AnmRgbValue AnmRgbValue::operator+(const AnmRgbValue &other) const
{
    return AnmRgbValue(r + other.r, g + other.g, b + other.b);
}

AnmRgbValue __stdcall ScaleAnmRgb(const AnmRgbValue &color, float scale)
{
    return AnmRgbValue(int(color.r * scale), int(color.g * scale), int(color.b * scale));
}

} // namespace th128
