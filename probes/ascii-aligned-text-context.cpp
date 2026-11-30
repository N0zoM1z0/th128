#include "ascii-inf-context.cpp"
#include "../src/AsciiAlignedText.hpp"

extern "C" unsigned int __stdcall AsciiAlignedTextProbe(
    AsciiAlignedText *ascii, AsciiAlignedText *other, const ZunVec3 *position,
    const char *text, int value)
{
    unsigned int result = AsciiInfProbe(ascii, position, text);
    result += ascii->CreateAlignedTextF(position, text, value).id;
    result += other->CreateAlignedTextF(position, text, value + 1).id;
    return result;
}
