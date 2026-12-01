#include "OpusWave10.hpp"

namespace th128 {
int __fastcall Ow10GradientCalc(void *argument) {
    Ow10ScreenEffect *effect = static_cast<Ow10ScreenEffect *>(argument);
    if (effect->state2C == 0) {
        if (effect->duration != 0 && effect->timer.current <= effect->duration)
            effect->alpha = (int)((effect->timer.currentF * 128.0) / effect->duration);
    } else {
        if (effect->timer.current <= 8)
            effect->alpha = 128 - (int)(effect->timer.currentF * 128.0 * 0.125);
        else
            return 7;
    }
    effect->timer.previous = effect->timer.current;
    if (*effect->timer.gameSpeed > (double)0.99f && *effect->timer.gameSpeed < 1.01f) {
        ++effect->timer.current;
        effect->timer.currentF = (float)(effect->timer.currentF + 1.0);
    } else {
        const float speed = *effect->timer.gameSpeed;
        effect->timer.currentF = speed + effect->timer.currentF;
        effect->timer.current = (int)effect->timer.currentF;
    }
    return 1;
}
}
