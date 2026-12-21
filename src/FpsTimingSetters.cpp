#include "PlayerReplayHelpers.hpp"

double __stdcall SetFpsCounterTime24(double time)
{
    return g_PrFpsCounter->d24 = time;
}

double __stdcall SetFpsCounterTime2C(double time)
{
    return g_PrFpsCounter->d2C = time;
}
