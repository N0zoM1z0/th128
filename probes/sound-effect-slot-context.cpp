#include "SoundEffectSlot.hpp"

extern "C" int __stdcall SoundEffectSlotProbe(th128::SoundEffectSlotView *manager, int slot, const char *path)
{
    return manager->LoadSoundEffectSlot(slot, path);
}
