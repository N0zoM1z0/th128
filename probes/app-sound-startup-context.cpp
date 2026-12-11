#include "SoundMgrWave.hpp"

namespace th128 {
void SoundStartupThread();
}

extern "C" int WINAPI SoundStartupProbe(th128::SmwSoundMgr *manager, HWND window)
{
    const int result = manager->Initialize(window);
    th128::SoundStartupThread();
    return result;
}
