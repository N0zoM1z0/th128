#include "OpusWave14.hpp"
#include <string.h>

namespace th128 {

void Ow14ReleaseLoadedAnm(int slot) {
    g_AnmManager->MarkResourceVmsForDelete(g_AnmManager->loadedAnms[slot]);
}

void Ow14ReleaseOwnerAnm(Ow14ResourceOwner *owner) {
    g_AnmManager->MarkResourceVmsForDelete(owner->resource);
}

void Ow14ResetBulletManager() {
    Ow14BulletManager *mgr = g_Ow14BulletManager;
    g_AnmManager->MarkResourceVmsForDelete(mgr->anm);
    memset(mgr->bullets, 0, sizeof(mgr->bullets));
    mgr->nextBullet = mgr->bullets;
    *(short *)&mgr->bullets[0x8A780E - 0x64] = 6;
}

int Ow14IsGuiPanelVmAlive() {
    Ow14Panel *panel = g_Ow14Gui->panel;
    if (panel != 0 && Ow14ResolveVm(&panel->vm) != 0) {
        return 1;
    }
    return 0;
}

void Ow14StopTitleVm(int slot, Ow14TitleMenu *menu, short interrupt) {
    g_AnmManager->StopVmById(menu->ids[slot], interrupt);
}

void Ow14StopAndClearTitleVm(Ow14TitleMenu *menu, int slot) {
    g_AnmManager->StopVmById(menu->ids[slot], 1);
    menu->ids[slot].id = 0;
}

int Ow14IsTitleVmAlive(int slot, Ow14TitleMenu *menu) {
    return g_AnmManager->GetVmById(menu->ids[slot]) != 0;
}

void Ow14StopHelpVm(int slot, Ow14HelpMenu *menu) {
    g_AnmManager->StopVmById(menu->ids[slot], 1);
}

} // namespace th128
