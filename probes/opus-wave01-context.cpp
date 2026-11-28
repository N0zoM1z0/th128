#include "../src/OpusWave01.hpp"

extern "C" int __stdcall OpusWave01Probe(unsigned int a, void *p0, void *p1) {
    th128::Ow1UnlinkEnemy((th128::Ow1Enemy *)p0);
    th128::Ow1UnlinkEnemy((th128::Ow1Enemy *)p1);
    th128::Ow1CopyStripPairs((th128::Ow1Strip *)p0);
    th128::Ow1CopyStripPairs((th128::Ow1Strip *)p1);
    th128::Ow1SetMode((th128::Ow1ModeOwner *)p0, (int)a);
    th128::Ow1SetMode((th128::Ow1ModeOwner *)p1, (int)a + 1);
    return (int)a;
}
