#include "OpusWave10.hpp"

namespace th128 {

void Ow10ScreenEffect::Start(int effectType, int effectDuration, int p20, int p24, int p28, int drawPriority) {
    switch (effectType) {
    case 0:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10FadeCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10FadeDrawB, this, drawPriority);
        break;
    case 1:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10ShakeACalc, this, 15);
        break;
    case 2:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10FlashCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10FadeDrawA, this, drawPriority);
        break;
    case 3:
        alpha = 0xFF;
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10FadeCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10FadeDrawA, this, drawPriority);
        break;
    case 5:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10FlashCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10FadeDrawB, this, drawPriority);
        break;
    case 4:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10RectCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10RectDraw, this, drawPriority);
        break;
    case 6:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10GradientCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10GradientDrawA, this, drawPriority);
        break;
    case 7:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10GradientCalc, this, 15);
        drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10GradientDrawB, this, drawPriority);
        break;
    case 8:
        calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10ShakeBCalc, this, 15);
        break;
    }
    calcElem->onDeletion = Ow10EffectDeleted;
    ZunTimer *t = &timer;
    t->Initialize();
    t->currentF = 0.0f;
    t->current = 0;
    t->previous = -1;
    type = effectType;
    duration = effectDuration;
    param20 = p20;
    param24 = p24;
    param28 = p28;
}

} // namespace th128
