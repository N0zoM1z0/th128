#include "AsciiAlignedText.hpp"
#include <stdarg.h>
#include <stdio.h>

AsciiTextId __cdecl AsciiAlignedText::CreateAlignedTextF(
    const ZunVec3 *position, const char *format, ...)
{
    char buffer[256];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    AsciiTextId result;
    result = CreateText(position, buffer);
    entries[textCount - 1].alignmentX = 1;
    return result;
}
