#pragma once

#include "AnmManager.hpp"
#include "AnmVm.hpp"

namespace th128 {

// ---- MarkResourceVmsForDelete wrappers ----
void Ow14ReleaseLoadedAnm(int slot);           // 0x00411DC0
struct Ow14ResourceOwner {
    unsigned char pad00[0x10];
    AnmResource *resource;                     // +0x10
};
void Ow14ReleaseOwnerAnm(Ow14ResourceOwner *owner); // 0x00411E00

struct Ow14BulletManager {
    unsigned char pad000000[0x10];
    void *nextBullet;                          // +0x10
    unsigned char pad000014[0x64 - 0x14];
    unsigned char bullets[0x8A7F38];           // +0x64
    AnmResource *anm;                          // +0x8A7F9C
};
extern Ow14BulletManager *g_Ow14BulletManager; // 0x004B8930
void Ow14ResetBulletManager();                 // 0x004082C0

// ---- GetVmById liveness ----
struct Ow14Panel {
    unsigned char pad00[0x6C];
    AnmId vm;                                  // +0x6C
};
struct Ow14Gui {
    unsigned char pad0000[0x5A1C];
    Ow14Panel *panel;                          // +0x5A1C
};
extern Ow14Gui *g_Ow14Gui;                     // 0x004B8950
inline AnmVm *Ow14ResolveVm(AnmId *id) {
    AnmVm *vm = g_AnmManager->GetVmById(*id);
    if (vm == 0) {
        id->id = 0;
    }
    return vm;
}
int Ow14IsGuiPanelVmAlive();                   // 0x0043A3C0

// ---- slot-indexed VM ids ----
struct Ow14TitleMenu {
    unsigned char pad000[0x2C8];
    AnmId ids[0xE0];                           // +0x2C8
};
void Ow14StopTitleVm(int slot, Ow14TitleMenu *menu, short interrupt); // 0x00444E70
void Ow14StopAndClearTitleVm(Ow14TitleMenu *menu, int slot);           // 0x00444E10
int Ow14IsTitleVmAlive(int slot, Ow14TitleMenu *menu);                 // 0x00445080
struct Ow14HelpMenu {
    unsigned char pad000[0x100];
    AnmId ids[32];                             // +0x100
};
void Ow14StopHelpVm(int slot, Ow14HelpMenu *menu);                    // 0x004278B0

} // namespace th128
