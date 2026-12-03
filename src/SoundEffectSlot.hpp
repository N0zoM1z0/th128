#pragma once

#include "FileSystem.hpp"

namespace th128 {

struct SoundEffectSlotView
{
    unsigned char unknown[0x20A8];
    void *waveBuffers[65];

    int LoadSoundEffectSlot(int slot, const char *path);

    int LoadSlotContents(int slot, const char *path)
    {
        void *data = FileSystem::OpenPath(path, 0, 0);
        waveBuffers[slot] = data;
        return data != 0 ? 0 : -1;
    }
};

} // namespace th128
