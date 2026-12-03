#include "AsciiStartup.hpp"

extern "C" th128::AsciiStartup *__stdcall AsciiFactoryProbe()
{
    return th128::CreateAsciiStartup();
}
