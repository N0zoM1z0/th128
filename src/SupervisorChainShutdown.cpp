#include "Chain.hpp"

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

} // namespace th128
