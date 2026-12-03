#pragma once

namespace th128 {

struct SoundEffectSlotView
{
    unsigned char unknown[0x20A8];
    void *waveBuffers[65];

    int LoadSoundEffectSlot(int slot, const char *path);
};

} // namespace th128
