#include "Chain.hpp"

#include <new>

namespace th128 {

struct ChainShutdownView
{
    ChainElem calc;
    ChainElem draw;
    ChainNode *current;
    int isShutdown;

    ~ChainShutdownView()
    {
        reinterpret_cast<Chain *>(this)->Release();
    }
};

void __stdcall DestroyChainInPlace(ChainShutdownView *owner)
{
    owner->~ChainShutdownView();
}

ChainShutdownView *__stdcall DeleteChain(ChainShutdownView *owner)
{
    owner->~ChainShutdownView();
    ::operator delete(owner);
    return owner;
}

} // namespace th128
