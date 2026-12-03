#include "LifecycleWaveB.hpp"
#include <new>

namespace th128 {

void DestroyScreenEffect(LwbSimpleChainOwner *effect)
{
    if (effect != NULL)
    {
        effect->~LwbSimpleChainOwner();
        ::operator delete(effect);
    }
}

} // namespace th128
