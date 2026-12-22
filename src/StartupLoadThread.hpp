#pragma once
#include "AnmManager.hpp"
#include "Chain.hpp"
#include "ReplayScoreWave.hpp"
#include "OpusWave23.hpp"

namespace th128 {
// Fields of the startup owner (0x004B8A64) touched by its loader thread.
struct StartupOwner {
    unsigned char unknown000[0x08];
    ChainElem *calcElem;                // +0x008
    ChainElem *drawElem;                // +0x00C
    unsigned char unknown010[0x51C - 0x10];
    AnmResource *signature;             // +0x51C
    int signatureReady;                 // +0x520
    int textStarted;                    // +0x524
};
// Receiver of the BGM archive open at 0x00457D80; body not yet recovered.
struct BgmArchiveOwner {
    void OpenArchive();
};
}

extern th128::StartupOwner *g_StartupOwner;     // 0x004B8A64
extern unsigned char *g_StartupBgmFormat;       // 0x004D73EC
extern char g_StartupBgmArchiveName[];          // 0x004DAD94
extern th128::RswScoreFile *g_StartupScoreFile; // 0x004B8A88
