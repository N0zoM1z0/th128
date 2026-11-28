#pragma once

#include "ScreenFadeWave.hpp"

namespace th128 {

// Screen-effect chain callbacks sharing SfwScreenEffect's layout (src/ScreenFadeWave.hpp).
int __fastcall Ow11FadeCalc(void *arg);       // 0x004567D0
int __fastcall Ow11FadeDrawPlayfield(void *arg);  // 0x00456D40
int __fastcall Ow11RectDrawPlayfield(void *arg);  // 0x00456FC0
int __fastcall Ow11FadeDrawScreen(void *arg);     // 0x00456E60
int __fastcall Ow11FadeDrawInner(void *arg);      // 0x00456EA0

} // namespace th128
