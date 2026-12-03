#include "LifecycleWaveB.hpp"

namespace th128 {
void DestroyScreenEffect(LwbSimpleChainOwner *effect);
}

extern "C" void __stdcall ScreenEffectShutdownProbe(th128::LwbSimpleChainOwner *effect)
{
    th128::DestroyScreenEffect(effect);
}
