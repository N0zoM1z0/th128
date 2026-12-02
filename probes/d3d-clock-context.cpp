#include "../src/D3DThreadInf.hpp"
typedef int (__cdecl *D3DClockRoutine)();
extern "C" D3DClockRoutine __stdcall D3DClockProbe()
{
    return D3DClockEntry;
}
