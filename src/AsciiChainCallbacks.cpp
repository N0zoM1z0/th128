#include "AsciiChainCallbacks.hpp"
#include "AsciiInfCore.hpp"
#include "AsciiInfHelpers.hpp"

namespace th128 {
int __fastcall CalcAsciiPopups(void *arg)
{
    AsciiInfCore *ascii = static_cast<AsciiInfCore *>(arg);
    static_cast<AsciiInf *>(arg)->ResetStyle();
    ascii->UpdatePopups();
    ascii->frameCount += 1;
    return 1;
}

int __fastcall DrawAsciiLayer0(void *arg)
{
    return static_cast<AsciiInfCore *>(arg)->DrawLayer(0);
}

int __fastcall DrawAsciiLayer1(void *arg)
{
    return static_cast<AsciiInfCore *>(arg)->DrawLayer1();
}
}
