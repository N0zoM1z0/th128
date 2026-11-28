#include "../src/OpusWave08.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
SoundManager g_SoundManager;
SfxDesc g_SfxTable[80];
SoundManager *g_Ow8ProbeSoundManagerAddr = &g_SoundManager;
extern void *g_Ow8Escape;

extern "C" int __stdcall OpusWave08Probe(int a, const char *s0, const char *s1) {
    g_Ow8Escape = &th128::g_Ow8Game;
    int r = th128::Ow8PlayBgmFile(a, s0);
    r += th128::Ow8PlayBgmFile(a + 1, s1);
    r += th128::Ow8PlayBgmAndMarkHeard(a, s0);
    r += th128::Ow8PlayBgmAndMarkHeard(a + 2, s1);
    ((SoundManager *)s0)->EnqueueBgmCommand(a, a + 1, s1);
    th128::Ow8BgmSetVolume(&g_SoundManager);
    th128::Ow8BgmSetVolume((SoundManager *)s1);
    th128::Ow8BgmUnpause();
    th128::Ow8BgmPause();
    r += th128::Ow8BgmRestart();
    r += th128::Ow8BgmPlayHeard(a, a + 1);
    r += th128::Ow8BgmPlayHeard(a + 3, a);
    r += th128::Ow8BgmFadeOut((float)a);
    r += th128::Ow8BgmFadeOut((float)r);
    th128::Ow8AddBomb();
    th128::Ow8AddBomb();
    g_SoundManager.PlaySfx(a);
    return r;
}
