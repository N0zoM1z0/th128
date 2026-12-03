#include "SoundStreamPlay.hpp"
#include "SoundIoWave.hpp"

extern "C" HRESULT __stdcall SoundStreamPlayProbe(th128::SoundPlayView *sound,
    th128::SiwSound *io, th128::SiwDsBuffer *buffer, int repeat, int volume)
{
    io->FillBufferWithSound(buffer, repeat);
    sound->SetVolume(volume);
    return sound->Play();
}
