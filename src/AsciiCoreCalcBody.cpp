#include "AsciiInfCore.hpp"
#include "AsciiInfHelpers.hpp"

namespace th128 {
int CalcAsciiFrame(AsciiInfCore *ascii)
{
    reinterpret_cast<AsciiInf *>(ascii)->ResetStyle();
    ascii->UpdatePopups();
    ascii->frameCount += 1;
    return 1;
}
}
