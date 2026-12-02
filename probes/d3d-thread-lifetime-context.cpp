#include "../src/D3DThreadInf.hpp"
extern "C" D3DThreadInf *__stdcall D3DThreadLifetimeProbe(D3DThreadInf *object, int operation)
{
    if (operation == 0) DestroyD3DThreadInPlace(object);
    else if (operation == 1) delete object;
    return &g_D3DThread;
}
