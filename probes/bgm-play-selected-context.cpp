#include "BgmPlaySelected.hpp"

extern "C" int __stdcall BgmPlaySelectedProbe(th128::BgmPlaySelectedView *manager, int track, CSoundStream *otherStream)
{
    otherStream->Play();
    return manager->PlaySelected(track);
}
