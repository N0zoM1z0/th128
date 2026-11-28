#include "../src/OpusWave09.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
SoundManager g_SoundManager;
SfxDesc g_SfxTable[80];
SoundManager *g_Ow9ProbeSoundManagerAddr = &g_SoundManager;
extern void *g_Ow9Escape;
extern void *g_Ow9Escape2;

extern "C" int __stdcall OpusWave09Probe(int a, th128::Ow9PauseMenu *m0, th128::Ow9PauseMenu *m1) {
    g_Ow9Escape = &th128::g_Ow9Game;
    g_Ow9Escape2 = (void *)&th128::Ow9AddIceGauge;
    th128::Ow9AddIceGauge(a);
    th128::Ow9AddIceGauge(a + 1);
    m0->Resume();
    m1->Resume();
    g_SoundManager.PlaySfx(a);
    ((SoundManager *)m0)->EnqueueBgmCommand(a, a + 1, (const char *)m1);
    Oc1ShowGuiAnms((Oc1GuiPanel *)m0);
    a += ((th128::Ow9Bullet *)m0)->WrapAround();
    a += ((th128::Ow9Bullet *)m1)->WrapAround();
    return a;
}
