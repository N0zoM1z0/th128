#include "MenuCursorOperators.hpp"

extern "C" int __stdcall MenuCursorOperatorsProbe(th128::MenuCursorOperators *cursor, int delta, int current)
{
    const int advance = (*cursor += delta);
    const int retreat = (*cursor -= delta);
    return advance + retreat + (*cursor == current) + (*cursor != current) + (*cursor < current);
}
