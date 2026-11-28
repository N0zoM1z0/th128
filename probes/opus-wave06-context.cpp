#include "../src/OpusWave06.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager = 0;
AnmManager **g_Ow6ProbeAnmMgrAddr = &g_AnmManager;

extern "C" int __stdcall OpusWave06Probe(th128::Ow6TitleMenu *menu, th128::Ow6Gui *gui, float f, int n) {
    if (n == 3) {
        for (int s = 0xB0; s < 0xD2; s++) {
            menu->ClearChildVisible(0xD2, s);
            menu->ClearChildVisible(n + s, s);
        }
        return 0;
    }
    for (int s = 0xB0; s < 0xD2; s++) {
        menu->SetChildVisible(s);
    }
    gui->SetGaugeChildValue(f, n);
    gui->SetGaugeChildValue(f + 1.0f, n + 1);
    th128::Ow6GuiEndBonus();
    th128::Ow6GuiEndBonus();
    AnmId other = { (unsigned int)n };
    g_AnmManager->StopVmById(other, (short)n);
    if (((AnmManager *)gui)->GetVmById(other) != 0) {
        return 2;
    }
    return 1;
}
