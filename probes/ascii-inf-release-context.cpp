#include "AsciiInfRelease.hpp"

extern "C" void __stdcall AsciiReleaseProbe()
{
    th128::ReleaseAsciiInf();
}
