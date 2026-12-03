#pragma once

#include "MenuCursor.hpp"

namespace th128 {
struct MenuCursorOperators : MenuCursor {
    int operator+=(int delta);
    int operator-=(int delta);
    int operator==(int current) const;
    int operator!=(int current) const;
    int operator<(int current) const;
};
}
