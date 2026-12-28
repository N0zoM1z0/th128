#include "GameWindowState.hpp"
#include "Supervisor.hpp"

#include <mmsystem.h>


double __cdecl GetElapsedSeconds()
{
    double elapsed;
    LARGE_INTEGER now;
    g_Supervisor.EnterCriticalSection(5);
    if (g_GameWindow.clockFrequency.QuadPart != 0)
    {
        QueryPerformanceCounter(&now);
        elapsed = (double)(now.QuadPart - g_GameWindow.clockStart.QuadPart) / (double)g_GameWindow.clockFrequency.QuadPart;
        if (g_GameWindow.timeOrigin > elapsed)
        {
            g_GameWindow.timeOrigin = elapsed;
        }
        g_Supervisor.LeaveCriticalSection(5);
        return elapsed - g_GameWindow.timeOrigin;
    }
    double nowMs = (double)timeGetTime();
    if (g_GameWindow.timeOrigin > nowMs)
    {
        g_GameWindow.timeOrigin = nowMs;
    }
    double result = (nowMs - g_GameWindow.timeOrigin * 1000.0) / 1000.0;
    g_Supervisor.LeaveCriticalSection(5);
    return result;
}
