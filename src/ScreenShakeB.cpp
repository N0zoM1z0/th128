#include "ScreenShakeB.hpp"

namespace th128 {
int __fastcall Ow10ShakeBCalc(void *arg) {
    Ow10ScreenEffect *effect = (Ow10ScreenEffect *)arg;
    if (g_SfwPaused != 0) {
        return 7;
    }
    if (g_SfwStage == NULL || (g_SfwStage->bits.b0 | g_SfwStage->bits.b2) != 0 || (g_SfwStage->flags60 & 0x72) != 0) {
        return 1;
    }
    effect->timer.Increment();
    float ratio;
    if (effect->timer.current < effect->param20) {
        ratio = effect->timer.currentF / (float)effect->param20;
    } else if (effect->timer.current < effect->param20 + effect->param24) {
        ratio = 1.0f;
    } else if (effect->timer.current < effect->param20 + effect->param24 + effect->param28) {
        float rem = (float)((unsigned int)effect->param20 + (unsigned int)effect->param24 + (unsigned int)effect->param28) - effect->timer.currentF;
        ratio = rem / (float)(unsigned int)effect->param28;
    } else {
        return 7;
    }
    float amp = (float)effect->duration * ratio;
    switch (g_ScreenShakeRng.GetU32() % 3) {
    case 0: g_SfwShakeX = 0.0f; break;
    case 1: g_SfwShakeX = amp; break;
    case 2: g_SfwShakeX = -amp; break;
    }
    switch (g_ScreenShakeRng.GetU32() % 3) {
    case 0: g_SfwShakeY = 0.0f; break;
    case 1: g_SfwShakeY = amp; break;
    case 2: g_SfwShakeY = -amp; break;
    }
    return 1;
}
}
