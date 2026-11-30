#include "ascii-aligned-text-context.cpp"
#include "../src/AlignedTextDraw.hpp"

extern "C" int __stdcall AlignedTextDrawProbe(AsciiAlignedText *ascii, AsciiAlignedText *other,
    const ZunVec3 *position, const char *text, int value) {
    int result = AsciiAlignedTextProbe(ascii, other, position, text, value);
    result += ((th128::AlignedScriptTest *)ascii)->Draw() + ((th128::AlignedScriptTest *)other)->Draw();
    result += ((th128::AlignedSoundTest *)ascii)->Draw() + ((th128::AlignedSoundTest *)other)->Draw();
    result += GmFpsCounterDraw((GmFpsCounter *)ascii) + GmFpsCounterDraw((GmFpsCounter *)other);
    return result;
}
