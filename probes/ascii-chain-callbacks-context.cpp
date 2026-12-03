#include "AsciiChainCallbacks.hpp"
#include "AsciiInfCore.hpp"
#include "Chain.hpp"

extern "C" int __stdcall AsciiChainCallbacksProbe(AsciiInfCore *ascii,
    ChainCallback *calc, ChainCallback *draw)
{
    *calc = th128::CalcAsciiPopups;
    *draw = th128::DrawAsciiLayer1;
    const int direct = ascii->DrawLayer1();
    const int updated = th128::CalcAsciiPopups(ascii);
    return direct + updated + th128::DrawAsciiLayer1(ascii);
}
