#pragma once
#include "Chain.hpp"
#include "PlayerReplayHelpers.hpp"

namespace th128 {
// Lifetime view of the replay manager (RibReplayMgr layout, 0x4B4 bytes; the
// constructor clears the whole object).
struct ReplayManagerView
{
    unsigned char unknown000[8];
    ChainElem *calcElement;         // +0x008
    ChainElem *drawElement;         // +0x00C
    unsigned char unknown010[8];
    unsigned char *fileData;        // +0x018
    unsigned char *dataHeader;      // +0x01C
    unsigned char *stageData[17];   // +0x020
    unsigned char unknown064[0x138 - 0x64];
    PrStageEntry24 slots[17];       // +0x138
    unsigned char unknown39C[0x3A8 - 0x39C];
    ChainElem *stageElement;        // +0x3A8
    int stage;                      // +0x3AC
    unsigned char unknown3B0[0x4B4 - 0x3B0];

    ReplayManagerView();                   // 0x00440960
    ~ReplayManagerView();
    ReplayManagerView *DestroySelf();      // 0x004410D0
};

void __stdcall ReleaseReplayManager(ReplayManagerView *replay);  // 0x004411B0
}
