#include "AsciiChainCallbacks.hpp"
#include "AsciiInfCore.hpp"
#include "Chain.hpp"

extern "C" int __stdcall AsciiChainCallbacksProbe(AsciiInfCore *ascii,
    ChainCallback *calc, ChainCallback *draw0, ChainCallback *draw1)
{
    *calc = th128::CalcAsciiPopups;
    *draw0 = th128::DrawAsciiLayer0;
    *draw1 = th128::DrawAsciiLayer1;
    const int direct = ascii->DrawLayer1();
    const int updated = th128::CalcAsciiPopups(ascii);
    const int first = th128::DrawAsciiLayer0(ascii);
    return direct + updated + first + th128::DrawAsciiLayer1(ascii);
}
