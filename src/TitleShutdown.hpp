#pragma once

#include "Chain.hpp"
#include "ThreadInf.hpp"
#include "AnmManager.hpp"
#include "ReplayWave1.hpp"
#include "TitleArchiveHelpers.hpp"
#include "ZunTimer.hpp"

namespace th128 {

// Target RTTI: TitleInf; only the observed fields and virtual slot are named.
class TitleInf {
public:
    unsigned int flags;
    unsigned char unknown008[4];
    ChainElem *calcElem;
    ChainElem *drawElem;
    unsigned char unknown014[0x14];
    TaMenuBlock menu028;
    TaMenuBlock menu100;
    TaMenuBlock menu1D8;
    unsigned char unknown2B0[4];
    ZunTimer timer;
    unsigned char unknown2C8[0x358];
    AnmId selectedVm;
    unsigned char unknown624[0x5320];
    TaMenuBlock menu5944;
    unsigned char unknown5A1C[0x18];
    Rw1ReplayManager *replays[100];
    void *buffer;
    unsigned char unknown5BC8[8];
    ThreadInf thread;

    // Slot 0 returns 0x5BEC; its original source name is unknown.
    virtual int GetSize() { return sizeof(TitleInf); }
    TitleInf();
    ~TitleInf();
    static TitleInf *Create();
};

extern TitleInf *g_TitleInf;

} // namespace th128
