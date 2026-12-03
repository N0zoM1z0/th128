#include "AsciiChainDraw.hpp"
#include "AsciiInfCore.hpp"

namespace th128 {
int __fastcall DrawAsciiLayer1(void *arg)
{
    return static_cast<AsciiInfCore *>(arg)->DrawLayer1();
}
}
