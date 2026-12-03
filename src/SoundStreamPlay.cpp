#include "SoundStreamPlay.hpp"
#include "SoundIoWave.hpp"

#include <dsound.h>

namespace th128 {

HRESULT SoundPlayView::Play()
{
    if (buffers == NULL)
        return (HRESULT)0x800401F0;
    IDirectSoundBufferFullView *buffer = GetFreeBuffer();
    if (buffer == NULL)
        return E_FAIL;
    int restored;
    HRESULT result = RestoreBuffer(buffer, &restored);
    if (FAILED(result))
        return result;
    if (restored != 0)
    {
        result = reinterpret_cast<SiwSound *>(this)->FillBufferWithSound(reinterpret_cast<SiwDsBuffer *>(buffer), FALSE);
        if (FAILED(result))
            return result;
        Reset();
    }
    fadeMode = 0;
    fadeRemaining = 0;
    fadeTotal = 0;
    SetVolume(0);
    isPlayingFlag = 1;
    field20 = 0;
    field24 = DSBPLAY_LOOPING;
    field2C = 0;
    return reinterpret_cast<IDirectSoundBuffer *>(buffer)->Play(0, 0, DSBPLAY_LOOPING);
}

} // namespace th128
