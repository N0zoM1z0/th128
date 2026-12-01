#include "OpusWave10.hpp"
extern "C" void __stdcall ScreenGradientProbe(th128::Ow10ScreenEffect *effect,
    const int *parameters) {
    effect->Start(parameters[0], parameters[1], parameters[2],
        parameters[3], parameters[4], parameters[5]);
}
