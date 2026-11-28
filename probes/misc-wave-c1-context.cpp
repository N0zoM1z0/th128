#include "../src/MiscWaveC1.hpp"

namespace th128 {
Mc1Stats4B8934 *g_Mc1Stats;
}

extern "C" int __stdcall MiscWaveC1Probe(int *a, int *b) {
    th128::g_Mc1Stats = (th128::Mc1Stats4B8934 *)b;
    th128::Mc1DecodeEncodedPair(a, b);
    th128::Mc1DecodeEncodedPair(b, a);
    return *a + *b;
}
