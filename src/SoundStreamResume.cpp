#include "SoundStreamResume.hpp"

namespace th128 {

HRESULT SoundResumeView::ResumePaused()
{
    if (buffers == NULL)
        return (HRESULT)0x800401F0;
    if (isPausedFlag == 0)
        return (HRESULT)0x800401F0;
    isPausedFlag = 0;
    waveFile->ReopenTrack(waveFile->trackInfo, waveFile->savedFilePos);
    IDirectSoundBufferStreamView *buffer = buffers[0];
    isPlayingFlag = 1;
    return buffer->Play(0, playPriority, playFlags);
}

} // namespace th128
