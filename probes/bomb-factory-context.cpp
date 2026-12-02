#include "../src/BombFactory.hpp"

BombState *g_BombState;
typedef BombState *(*BombFactoryFunction)();

extern "C" BombFactoryFunction __stdcall BombFactoryProbe()
{
    return &CreateBombState;
}
