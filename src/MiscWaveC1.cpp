#include "MiscWaveC1.hpp"

namespace th128 {

// 0x00420020: decode the obfuscated stat at +0xA8 into a (0..999, 0..99) pair,
// returning (999, 99) when its embedded check digits disagree.
void __stdcall Mc1DecodeEncodedPair(int *outHigh, int *outLow) {
    Mc1Stats4B8934 *stats = g_Mc1Stats;
    if (stats->encodedValue / 100000 - 22 !=
        (stats->encodedValue / 100 % 1000 + 934) % 1000 + (stats->encodedValue % 100 + 67) % 100) {
        *outHigh = 999;
        *outLow = 99;
        return;
    }
    int low = stats->encodedValue % 100;
    *outHigh = (stats->encodedValue / 100 % 1000 + 934) % 1000;
    *outLow = (low + 67) % 100;
}

} // namespace th128
