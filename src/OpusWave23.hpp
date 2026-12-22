#pragma once

#include "Chain.hpp"
#include "ThreadInf.hpp"

namespace th128 {

// ---- 0x00433110: laser mother startup (callbacks + loader thread) ----
int __fastcall Ow23MotherCalc(void *arg);          // 0x004335B0
int __fastcall Ow23MotherDraw(void *arg);          // 0x004335C0
unsigned int __cdecl Ow23MotherThread(void *arg); // 0x00432F50 (returns with RET)
struct Ow23Mother {
    unsigned char pad00[0x08];
    ChainElem *calcElem;  // +0x08
    ChainElem *drawElem;  // +0x0C
    ThreadInf thread;     // +0x10
};
int __stdcall Ow23MotherInit(Ow23Mother *mother);

} // namespace th128
