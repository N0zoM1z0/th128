#include "../src/AsciiNumber.hpp"

extern "C" unsigned int __stdcall AsciiNumberProbe(
    AsciiTextId *out, int value, const ZunVec3 *position,
    AsciiInf *ascii, const char *text) {
    AsciiTextId number = static_cast<th128::AsciiNumberText *>(g_AsciiInf)->CreateCommaNumber(value, position);
    *out = number;
    AsciiTextId plain = ascii->CreateText(position, text);
    return number.id + plain.id;
}
