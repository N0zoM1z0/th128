#pragma once

#include "AnmVm.hpp"
#include "Chain.hpp"

namespace th128 {
struct AsciiOwnedVm : AnmVm {
    ~AsciiOwnedVm();
};

struct AsciiStartupEntry {
    unsigned char fields[0x150];
    ZunTimer timer;
    AsciiStartupEntry() {}
};

struct AsciiStartup {
    AsciiStartup();
    ~AsciiStartup();
    virtual unsigned int GetStructSize() { return sizeof(*this); }

    unsigned int flags;
    unsigned int unknown008;
    ChainElem *calc;
    ChainElem *draw0;
    AsciiOwnedVm first;
    AsciiOwnedVm second;
    AsciiStartupEntry entries[0x141];
    int entryCount;
    int color;
    unsigned char unknown1C850[8];
    float scaleX, scaleY;
    unsigned int unknown1C860, unknown1C864;
    unsigned char unknown1C868[0x10];
    int unknown1C878, unknown1C87C;
    unsigned char unknown1C880[0x0C];
    int fontId;
    int frameCount;
    AnmResource *resource;
    unsigned int unknown1C898;
    unsigned int unknown1C89C;
    ChainElem *draw1;
    ChainElem *draw2;

    int Initialize();
};

typedef char AsciiStartupFirst[(offsetof(AsciiStartup, first) == 0x14) ? 1 : -1];
typedef char AsciiStartupSecond[(offsetof(AsciiStartup, second) == 0x4FC) ? 1 : -1];
typedef char AsciiStartupResource[(offsetof(AsciiStartup, resource) == 0x1C894) ? 1 : -1];
typedef char AsciiStartupSize[(sizeof(AsciiStartup) == 0x1C8A8) ? 1 : -1];

extern AsciiStartup *g_AsciiStartup;
AsciiStartup *CreateAsciiStartup();
}
