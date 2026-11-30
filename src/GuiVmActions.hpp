#pragma once

#include "AnmManager.hpp"

namespace th128 {

// Partial views of the GUI action fields and the player's ANM resource.
struct GuiVmActionState {
    unsigned char unknown0000[0x5904];
    AnmResource *rowResource;
    unsigned char unknown5908[0x5A30 - 0x5908];
    AnmId playerVm;

    void CreateRowVm();
    void ReplacePlayerVm(int index);
};

struct GuiActionPlayerState {
    unsigned char unknown000[0x10];
    AnmResource *resource;
};

extern GuiActionPlayerState *g_GuiActionPlayer;
extern int g_GuiActionNextScene;
extern unsigned int g_GuiStageFlags;

} // namespace th128
