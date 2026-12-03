#include "ReplayDataHeader.hpp"

extern "C" th128::ReplayDataHeader *__stdcall ReplayDataHeaderProbe()
{
    return new th128::ReplayDataHeader;
}
