#include "LifecycleWaveA.hpp"

#include <new>

namespace th128 {
// 0x0040D810: shut down and free a card owner, returning the pointer.
LwaCardInf *DeleteCardInf(LwaCardInf *card)
{
    card->Shutdown();
    ::operator delete(card);
    return card;
}
}
