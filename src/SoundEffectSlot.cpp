#include "FileSystem.hpp"
#include "SoundEffectSlot.hpp"

namespace th128 {

int SoundEffectSlotView::LoadSoundEffectSlot(int slot, const char *path)
{
    void *data = FileSystem::OpenPath(path, 0, 0);
    waveBuffers[slot] = data;
    return data != 0 ? 0 : -1;
}

} // namespace th128
