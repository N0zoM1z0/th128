#include "DebugMenu.hpp"
#include "EhBatchA.hpp"
#include "GuiStageCleanup.hpp"
namespace th128 {
extern DebugMenu *g_DebugMenu;
void CreateDebugText();
void __stdcall CreateDebugEnemies(const char *filename);
unsigned int LoadDebugMenuScript()
{
    DebugMenu *menu = g_DebugMenu;
    EbaCreatePlayer();
    EbaCreateBulletMgr();
    EbaCreateLaserMgr();
    CreateDebugText();
    CreateDebugEnemies(menu->files[menu->file.value]);
    GuiStageState::Create();
    menu->subroutine.count = g_DebugMenuEnemies->scripts->subCount;
    menu->subroutine.Move(1);
    menu->subroutine.Move(-1);
    menu->state = 1;
    return 0;
}
}
