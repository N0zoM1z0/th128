#pragma once
#include "AsciiInf.hpp"

struct AsciiAlignedText : AsciiInf {
    AsciiTextId __cdecl CreateAlignedTextF(const ZunVec3 *position, const char *format, ...);
};
