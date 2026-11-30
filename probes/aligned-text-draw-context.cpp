#include "ascii-aligned-text-context.cpp"
#include "../src/AlignedTextDraw.hpp"
#include "Chain.hpp"

extern "C" int __stdcall AlignedTextDrawProbe(AsciiAlignedText *ascii, AsciiAlignedText *other,
    const ZunVec3 *position, const char *text, int value) {
    int result = AsciiAlignedTextProbe(ascii, other, position, text, value);
    result += ((th128::AlignedScriptTest *)ascii)->Draw() + ((th128::AlignedScriptTest *)other)->Draw();
    result += ((th128::AlignedSoundTest *)ascii)->Draw() + ((th128::AlignedSoundTest *)other)->Draw();
    result += GmFpsCounterDraw((GmFpsCounter *)ascii) + GmFpsCounterDraw((GmFpsCounter *)other);
    g_Chain->CreateAndRegisterDraw(th128::AlignedScriptTest::DrawHook, ascii, value);
    g_Chain->CreateAndRegisterDraw(th128::AlignedSoundTest::DrawHook, other, value + 1);
    return result;
}
