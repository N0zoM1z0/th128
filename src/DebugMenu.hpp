#pragma once
#include "ActorControl.hpp"
#include "MenuCursor.hpp"
#include "ThreadInf.hpp"
#include "EffectBitmapHelpers.hpp"
#include "CardIceHelpers.hpp"
#include "EclResource.hpp"
namespace th128 {
struct DebugChainOwner {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
};
struct DebugEnemyManager : DebugChainOwner {
    unsigned char unknown010[0xB4 - 0x10];
    SptResourceInf *scripts;
};
struct DebugMenu {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
    ThreadInf worker;
    unsigned int unknown02C;
    int state;
    char **files;
    int fileCount;
    MenuCursor column, file, subroutine;
    unsigned int unknown2C4;
    AnmVm vm;
    float field7B0, field7B4, field7B8;
    int field7BC;
    unsigned int flags7C0;
    int Update();
};
typedef char DebugMenuStateOffset[(offsetof(DebugMenu, state) == 0x30) ? 1 : -1];
typedef char DebugMenuColumnOffset[(offsetof(DebugMenu, column) == 0x3C) ? 1 : -1];
typedef char DebugMenuFileOffset[(offsetof(DebugMenu, file) == 0x114) ? 1 : -1];
typedef char DebugMenuSubOffset[(offsetof(DebugMenu, subroutine) == 0x1EC) ? 1 : -1];
typedef char DebugMenuVmOffset[(offsetof(DebugMenu, vm) == 0x2C8) ? 1 : -1];
typedef char DebugMenuTailOffset[(offsetof(DebugMenu, field7B0) == 0x7B0) ? 1 : -1];
typedef char DebugMenuSize[(sizeof(DebugMenu) == 0x7C4) ? 1 : -1];
union DebugMenuInput {
    unsigned int currentButtons;
    EffInputStateMini state;
};
extern DebugMenuInput g_DebugMenuInput;
extern DebugChainOwner *g_DebugMenuBullets;
extern DebugEnemyManager *g_DebugMenuEnemies;
extern EffMode558 g_FrameEffectMode;
unsigned int LoadDebugMenuScript();
unsigned int DebugMenuLoadThread();
}
