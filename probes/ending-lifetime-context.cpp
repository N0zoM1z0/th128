#include "../src/EndingLifetime.hpp"
extern "C" void __stdcall EndingLifetimeProbe(th128::EndingLifetimeOwner *owner,
    th128::EndingLifetimeState *state, CbcChain *chain, CbcChainElem *element) {
    owner->~EndingLifetimeOwner();
    state->~EndingLifetimeState();
    th128::DestroyEndingLifetimeOwner();
    CbcChainCut(chain, element);
}
