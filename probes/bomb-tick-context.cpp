#include "../src/BombState.hpp"
#include "../src/Chain.hpp"

extern "C" void __stdcall BombTickProbe(ChainElem *entry, BombState *state)
{
    entry->callback = &TickBombState;
    entry->arg = state;
}
