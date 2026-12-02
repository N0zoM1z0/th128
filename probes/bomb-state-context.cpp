#include "../src/BombState.hpp"
#include <new>

BombState *g_BombState;

extern "C" BombState *__stdcall BombStateProbe(void *storage)
{
    return new (storage) BombState;
}
