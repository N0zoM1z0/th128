#pragma once

#include "Chain.hpp"
#include "ThreadInf.hpp"
#include "AnmManager.hpp"
#include "ReplayWave1.hpp"

namespace th128 {

// Target RTTI: TitleInf; only the observed fields and virtual slot are named.
class TitleInf {
public:
    unsigned char unknown004[8];
    ChainElem *calcElem;
    ChainElem *drawElem;
    unsigned char unknown014[0x60C];
    AnmId selectedVm;
    unsigned char unknown624[0x5410];
    Rw1ReplayManager *replays[100];
    void *buffer;
    unsigned char unknown5BC8[8];
    ThreadInf thread;

    // Slot 0 returns 0x5BEC; its original source name is unknown.
    virtual int GetSize() { return sizeof(TitleInf); }
    ~TitleInf();
};

extern TitleInf *g_TitleInf;

} // namespace th128
