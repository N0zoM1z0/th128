#include "DirectSoundStream.hpp"
#include "SoundMgrWave.hpp"

extern "C" int __stdcall BgmReopenByNameProbe(const char *name, th128::SmwSoundMgr *manager,
    CWaveFileStream *wave, BgmTrackInfoStream *info, DWORD seekPosition)
{
    manager->FindTrackIndex(name);
    wave->ReopenTrack(info, seekPosition);
    return manager->OpenBgmByName(name);
}
