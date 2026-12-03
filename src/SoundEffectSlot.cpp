#include "SoundEffectSlot.hpp"

namespace th128 {

int SoundEffectSlotView::LoadSoundEffectSlot(int slot, const char *path)
{
    return LoadSlotContents(slot, path);
}

} // namespace th128
