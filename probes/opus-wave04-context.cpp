#include "../src/OpusWave04.hpp"

typedef int (th128::Ow4ReplayManager::*Ow4Callback)();
Ow4Callback g_Ow4Callbacks[] = { &th128::Ow4ReplayManager::OnTick };

extern "C" int __stdcall OpusWave04Probe(int a, void *p0, void *p1) {
    int r = ((th128::Ow4ReplayManager *)p0)->PlaybackFrame();
    r += ((th128::Ow4ReplayManager *)p1)->PlaybackFrame();
    r += (((th128::Ow4ReplayManager *)p1)->*g_Ow4Callbacks[(unsigned int)a % 1])();
    return r + a;
}
