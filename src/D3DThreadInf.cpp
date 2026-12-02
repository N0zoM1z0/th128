#include "D3DThreadInf.hpp"
D3DThreadInf g_D3DThread;
D3DThreadInf::D3DThreadInf() {}
D3DThreadInf::~D3DThreadInf() {}
double __cdecl GetElapsedSeconds();
void D3DThreadInf::RunClock()
{
    g_D3DThread.flags |= 2;
    while ((g_D3DThread.flags & 1) == 0)
    {
        double now;
        do
        {
            now = GetElapsedSeconds();
            g_D3DThread.elapsed = now;
            if (g_D3DThread.previous > now)
                g_D3DThread.nextTick = now;
            g_D3DThread.previous = now;
        } while (!(now > g_D3DThread.nextTick));
        do
        {
            g_D3DThread.nextTick += 1.0 / 60.0;
        } while (g_D3DThread.nextTick < now);
        ++g_D3DThread.ticks;
        Sleep(13);
    }
}
int __cdecl D3DClockEntry()
{
    D3DThreadInf::RunClock();
    g_D3DThread.stopRequested = 1;
    return 0;
}

void DestroyD3DThreadInPlace(D3DThreadInf *object)
{
    object->D3DThreadInf::~D3DThreadInf();
}
