#include "AsciiStartup.hpp"

extern "C" int __stdcall AsciiStartupProbe(th128::AsciiStartup *ascii)
{
    return ascii->Initialize();
}
