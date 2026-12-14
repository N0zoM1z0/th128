#include "DebugMenu.hpp"
#include "EhBatchA.hpp"
#include "GuiStageCleanup.hpp"
#include "NumericPopupLifecycle.hpp"
namespace th128 {
extern DebugMenu *g_DebugMenu;
void __stdcall CreateDebugEnemies(const char *filename);
unsigned int LoadDebugMenuScript()
{
    DebugMenu *menu = g_DebugMenu;
    EbaCreatePlayer();
    EbaCreateBulletMgr();
    EbaCreateLaserMgr();
    CreateNumericPopupPanel();
    CreateDebugEnemies(menu->files[menu->file.value]);
    GuiStageState::Create();
    menu->subroutine.count = g_DebugMenuEnemies->scripts->subCount;
    menu->subroutine.Move(1);
    menu->subroutine.Move(-1);
    menu->state = 1;
    return 0;
}
}
