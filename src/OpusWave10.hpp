#pragma once

#include "Chain.hpp"
#include "ZunTimer.hpp"

namespace th128 {

// Screen-effect chain callbacks (0x00456Cxx..0x00457270).
int __fastcall Ow10FadeCalc(void *arg);        // 0x004567D0
int __fastcall Ow10ShakeACalc(void *arg);      // 0x00457010
int __fastcall Ow10FlashCalc(void *arg);       // 0x00456CB0
int __fastcall Ow10FadeDrawA(void *arg);       // 0x00456D40
int __fastcall Ow10FadeDrawB(void *arg);       // 0x00456C20
int __fastcall Ow10RectCalc(void *arg);        // 0x00456EF0
int __fastcall Ow10RectDraw(void *arg);        // 0x00456FC0
int __fastcall Ow10GradientCalc(void *arg);    // 0x00456D90
int __fastcall Ow10GradientDrawA(void *arg);   // 0x00456E60
int __fastcall Ow10GradientDrawB(void *arg);   // 0x00456EA0
int __fastcall Ow10ShakeBCalc(void *arg);      // 0x00457110
int __fastcall Ow10EffectDeleted(void *arg);   // 0x00457270

// ---- 0x00457360: start a screen effect ----
struct Ow10ScreenEffect {
    unsigned int flags;
    unsigned char pad04[4];
    ChainElem *calcElem;   // +0x08
    ChainElem *drawElem;   // +0x0C
    int type;              // +0x10
    unsigned char pad14[4];
    int alpha;             // +0x18
    int duration;          // +0x1C
    int param20;           // +0x20
    int param24;           // +0x24
    int param28;           // +0x28
    int state2C;
    ZunTimer timer;        // +0x30

    void Start(int type, int duration, int param20, int param24, int param28, int drawPriority);
    void ResetTimer();
};

Ow10ScreenEffect *__stdcall Ow10CreateScreenEffect(int type, int duration, int param20, int param24, int param28, int drawPriority);

} // namespace th128
