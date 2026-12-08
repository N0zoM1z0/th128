#pragma once

#include "Chain.hpp"
#include "ZunTimer.hpp"
#include "AnmManager.hpp"

namespace th128 {

// ---- 0x0041F800: register a draw callback for an owner ----
int __fastcall Ow19OwnerDraw(void *arg); // 0x0041FB70
struct Ow19DrawOwner {
    unsigned char pad00[0x0C];
    ChainElem *drawElem; // +0x0C

    int RegisterDraw();
};

// ---- 0x00436470: register calc/draw callbacks and reset two timers ----
int __fastcall Ow19PairCalc(void *arg); // 0x00436EA0
int __fastcall Ow19PairDraw(void *arg); // 0x00436EB0
int __stdcall Ow19DrawTimedPair(void *pair); // 0x00436A10
struct Ow19TimedPair {
    unsigned char pad00[0x08];
    ChainElem *calcElem;  // +0x08
    ChainElem *drawElem;  // +0x0C
    ZunTimer timerA;      // +0x10
    ZunTimer timerB;      // +0x24

    int Register();
};

// ---- ANM slot release / preload wrappers (inlined AnmManager helpers) ----
int Ow19ReleaseFrontAnm();     // 0x00420380 (slot 5)
int Ow19ReleaseBulletAnm();    // 0x00408330 (slot 6)
void Ow19ReleaseSlot1Anm();    // 0x004450A0 (slot 1)
int Ow19ReleaseStageAnms();    // 0x00432EE0 (slots 5, 6)

} // namespace th128
