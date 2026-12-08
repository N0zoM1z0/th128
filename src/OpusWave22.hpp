#pragma once

#include "Chain.hpp"
#include "AnmManager.hpp"
#include "GameErrorContext.hpp"

namespace th128 {

// ---- 0x004081C0: bullet manager startup ----
int __fastcall Ow22BulletCalc(void *arg); // 0x004091A0
int __fastcall Ow22BulletDraw(void *arg); // 0x004091D0
struct Ow22BulletManager {
    unsigned char pad000000[0x08];
    ChainElem *calcElem;              // +0x08
    ChainElem *drawElem;              // +0x0C
    void *nextBullet;                 // +0x10
    unsigned char pad000014[0x64 - 0x14];
    unsigned char bullets[0x8A7F38];  // +0x64
    AnmResource *anm;                 // +0x8A7F9C

    int Initialize();
};

int Ow22PreloadFrontAnm();     // 0x00420350
int Ow22PreloadBulletAnm();    // 0x00408300
int Ow22PreloadFrontAndBulletAnm(); // 0x00432E80

} // namespace th128
