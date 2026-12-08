#include "../src/BombState.hpp"
#include "../src/Chain.hpp"
int TickBombStateDirect(BombState *state);
extern "C" void __stdcall BombTickProbe(ChainElem *entry, BombState *state);
extern "C" int __stdcall BombTickDirectProbe(ChainElem *entry, BombState *state)
{
    BombTickProbe(entry, state);
    return TickBombStateDirect(state) + TickBombStateDirect(state + 1);
}
