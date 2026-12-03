#pragma once

namespace th128 {

struct AnmVec2Value
{
    float x;
    float y;

    AnmVec2Value(float x, float y) : x(x), y(y) {}
    AnmVec2Value operator+(const AnmVec2Value &other) const;
};

} // namespace th128
