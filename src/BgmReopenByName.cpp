#include "DirectSoundStream.hpp"
#include "SoundManager.hpp"
#include "SoundMgrWave.hpp"

namespace th128 {

int SmwSoundMgr::OpenBgmByName(const char *name)
{
    if (g_SmwSoundMgr.stream542c == NULL)
        return -1;

    int index = g_SmwSoundMgr.FindTrackIndex(name);
    CSoundStream *stream = reinterpret_cast<CSoundStream *>(g_SmwSoundMgr.stream542c);
    CWaveFileStream *waveFile = stream->waveFile;
    waveFile->ReopenTrack(reinterpret_cast<BgmTrackInfoStream *>(&g_SmwSoundMgr.trackTable1984[index]), 0);
    SoundDebugLog("Streming BGM Reopen %d\r\n", index);
    return 0;
}

} // namespace th128
