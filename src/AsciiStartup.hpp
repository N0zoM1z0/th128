#pragma once

#include "AnmVm.hpp"
#include "Chain.hpp"

namespace th128 {
struct AsciiStartup {
    unsigned char unknown000[0x0C];
    ChainElem *calc;
    ChainElem *draw0;
    AnmVm first;
    AnmVm second;
    unsigned char unknown009E4[0x1C894 - 0x9E4];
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
}
