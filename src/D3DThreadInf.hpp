#pragma once
#include "ThreadInf.hpp"
#include <stddef.h>
#pragma pack(push, 4)
class D3DThreadInf : public ThreadInf
{
public:
    unsigned int unknown1c;
    unsigned int flags;
    double elapsed;
    double previous;
    double nextTick;
    unsigned char unknown3c[0x10];
    unsigned int ticks;
    static void RunClock();
};
#pragma pack(pop)
static_assert(offsetof(D3DThreadInf, flags) == 0x20, "worker flags offset");
static_assert(offsetof(D3DThreadInf, elapsed) == 0x24, "worker elapsed offset");
static_assert(offsetof(D3DThreadInf, ticks) == 0x4c, "worker ticks offset");
extern D3DThreadInf g_D3DThread;
int __cdecl D3DClockEntry();
