#include "opus-wave10-context.cpp"
#include "../src/SceneFlash.hpp"

extern "C" int __stdcall SceneFlashProbe(th128::Ow10ScreenEffect *e0, th128::Ow10ScreenEffect *e1, int a, ChainCallback cb) {
    int result = OpusWave10Probe(e0, e1, a, cb);
    th128::StartSceneFlash30();
    return result;
}
