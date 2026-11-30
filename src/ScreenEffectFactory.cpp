#include "OpusWave10.hpp"
#include <string.h>

namespace th128 {

void Ow10ScreenEffect::ResetTimer() {
    state2C = 1;
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}

Ow10ScreenEffect *__stdcall Ow10CreateScreenEffect(int type, int duration, int param20, int param24, int param28, int drawPriority) {
    Ow10ScreenEffect *effect = new Ow10ScreenEffect;
    if (effect != NULL) {
        memset(effect, 0, sizeof(*effect));
        effect->flags |= 2;
        effect->Start(type, duration, param20, param24, param28, drawPriority);
    }
    return effect;
}

} // namespace th128
