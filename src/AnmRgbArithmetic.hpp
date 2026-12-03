#pragma once

namespace th128 {

struct AnmRgbValue
{
    int r;
    int g;
    int b;

    AnmRgbValue(int r, int g, int b) : r(r), g(g), b(b) {}
    AnmRgbValue operator+(const AnmRgbValue &other) const;
};

AnmRgbValue __stdcall SubtractAnmRgb(const AnmRgbValue &a, const AnmRgbValue &b);
AnmRgbValue __stdcall ScaleAnmRgb(const AnmRgbValue &color, float scale);

} // namespace th128
