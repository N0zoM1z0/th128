#include "GuiStageCleanup.hpp"
#include "FileSystem.hpp"
#include "GameErrorContext.hpp"
#include "OpusWave02.hpp"
#include <string.h>

namespace th128 {

struct GuiStageResourcePaths {
    unsigned char unknown000[0x14];
    const char *dialogPath;
    const char *anmPath;
};

extern GuiStageResourcePaths *g_GuiStageResourcePaths;
extern char g_GuiResourcePath[];

void __cdecl GuiDialogTrace(...) {
}

int __stdcall InitializeGuiResources(GuiStageState *gui) {
    gui->rows[0].resource = AnmManager::PreloadAnm(27, g_GuiStageResourcePaths->anmPath);
    if (gui->rows[0].resource == NULL) {
        g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    if (g_SavedGuiDialogTable != NULL) {
        gui->dialogTable = g_SavedGuiDialogTable;
        GuiDialogTrace("%s load Skip\n", g_GuiStageResourcePaths->dialogPath);
        g_SavedGuiDialogTable = NULL;
    } else {
        const char *dialogPath = g_GuiStageResourcePaths->dialogPath;
        g_GuiResourcePath[0] = '\0';
        strcat(g_GuiResourcePath, dialogPath);
        gui->dialogTable = FileSystem::OpenPath(g_GuiResourcePath, NULL, 0);
        if (gui->dialogTable == NULL) {
            g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
            return -1;
        }
    }
    gui->timer58E0.Initialize();
    gui->timer58E0.currentF = 0.0f;
    gui->timer58E0.current = 0;
    gui->timer58E0.previous = -1;
    gui->field5A24 = -1;
    gui->field5A2C = -1;
    gui->scoreSnapshot = g_Ow2Game.score;
    return 0;
}

} // namespace th128
