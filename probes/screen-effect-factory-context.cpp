#include "opus-wave10-context.cpp"

extern "C" int __stdcall ScreenEffectFactoryProbe(th128::Ow10ScreenEffect *e0, th128::Ow10ScreenEffect *e1, int a, ChainCallback cb) {
    e0->ResetTimer();
    e1->ResetTimer();
    int result = OpusWave10Probe(e0, e1, a, cb);
    th128::Ow10ScreenEffect *effect = th128::Ow10CreateScreenEffect(a, a + 1, a + 2, a + 3, a + 4, a + 5);
    return result + (int)effect;
}
