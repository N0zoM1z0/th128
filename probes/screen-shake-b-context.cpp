#include "rng-context.cpp"
#include "../src/ScreenShakeB.hpp"

extern "C" int __stdcall ScreenShakeBProbe(th128::Ow10ScreenEffect *effect, Rng *a, Rng *b) {
    effect->calcElem = g_Chain->CreateAndRegisterCalcImmediate(th128::Ow10ShakeBCalc, effect, 15);
    int result = th128::Ow10ShakeBCalc(effect);
    return result + (int)RngProbe(a,b);
}
