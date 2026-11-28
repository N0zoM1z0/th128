#pragma once

namespace th128 {

struct Mc1Stats4B8934 {
    char pad00[0xA8];
    int encodedValue; // +0xA8
};

extern Mc1Stats4B8934 *g_Mc1Stats;

void __stdcall Mc1DecodeEncodedPair(int *outHigh, int *outLow);

} // namespace th128
