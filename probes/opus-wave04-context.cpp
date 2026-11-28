#include "../src/OpusWave04.hpp"

extern "C" int __stdcall OpusWave04Probe(int a, void *p0, void *p1) {
    int r = ((th128::Ow4ReplayManager *)p0)->PlaybackFrame();
    r += ((th128::Ow4ReplayManager *)p1)->PlaybackFrame();
    return r + a;
}
