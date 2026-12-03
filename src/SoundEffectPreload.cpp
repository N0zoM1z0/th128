#include "GameErrorContext.hpp"
#include "SoundAnmHelpers.hpp"
#include "SoundEffectSlot.hpp"
#include "SoundManager.hpp"

namespace th128 {

extern const char *g_SfxFilenames[65];

void SaSfxLoadThread()
{
    for (int i = 0; i < 65; ++i)
    {
        if (g_SaSoundState == 2)
            return;
        SoundEffectSlotView &manager = reinterpret_cast<SoundEffectSlotView &>(g_SoundManager);
        if (manager.LoadSlotContents(i, g_SfxFilenames[i]) != 0)
        {
            g_GameErrorContext.Log("error : Sound " "\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2 \x83\x66\x81\x5b\x83\x5e\x82\xf0\x8a\x6d\x94\x46" " %s\r\n", g_SfxFilenames[i]);
            return;
        }
    }
    while (g_SaSoundState == 0)
        Sleep(1);
}

} // namespace th128
