#include "AsciiInfCore.hpp"

namespace th128 {
int CalcAsciiFrame(AsciiInfCore *ascii);
}

extern "C" int __stdcall AsciiFrameBodyProbe(AsciiInfCore *ascii)
{
    return th128::CalcAsciiFrame(ascii);
}
