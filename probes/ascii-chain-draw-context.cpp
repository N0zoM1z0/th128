#include "AsciiChainDraw.hpp"
#include "AsciiInfCore.hpp"
#include "Chain.hpp"

extern "C" int __stdcall AsciiChainDrawProbe(AsciiInfCore *ascii, ChainCallback *draw)
{
    *draw = th128::DrawAsciiLayer1;
    const int direct = ascii->DrawLayer1();
    return direct + th128::DrawAsciiLayer1(ascii);
}
