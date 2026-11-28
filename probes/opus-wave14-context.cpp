#include "../src/OpusWave14.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow14ProbeAnmMgrAddr = &g_AnmManager;

extern "C" int __stdcall OpusWave14Probe(void *a, void *b, int s, int n) {
    using namespace th128;
    Ow14ReleaseLoadedAnm(s); Ow14ReleaseLoadedAnm(n);
    Ow14ReleaseOwnerAnm((Ow14ResourceOwner *)a); Ow14ReleaseOwnerAnm((Ow14ResourceOwner *)b);
    Ow14ResetBulletManager(); Ow14ResetBulletManager();
    int r = Ow14IsGuiPanelVmAlive() + Ow14IsGuiPanelVmAlive();
    for (int i = 0; i < n; i++) {
        Ow14StopTitleVm(i, (Ow14TitleMenu *)a, (short)s);
        Ow14StopAndClearTitleVm((Ow14TitleMenu *)b, i);
        r += Ow14IsTitleVmAlive(i, (Ow14TitleMenu *)a);
        Ow14StopHelpVm(i, (Ow14HelpMenu *)b);
    }
    ((AnmManager *)b)->MarkResourceVmsForDelete((AnmResource *)a);
    AnmId other = { (unsigned int)n };
    g_AnmManager->StopVmById(other, (short)n);
    if (((AnmManager *)b)->GetVmById(other) != 0) {
        return 2;
    }
    return r;
}
