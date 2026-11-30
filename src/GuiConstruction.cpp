#include "GuiStageCleanup.hpp"
#include "GameErrorContext.hpp"
#include <string.h>

namespace th128 {

GuiStageState *g_GuiStageState = NULL;

GuiStageState::GuiStageState() {
    memset(this, 0, sizeof(*this));
    ownerFlags |= 2u;
    g_GuiStageState = this;
}

int __stdcall InitializeGuiResources(GuiStageState *gui);
int __fastcall GuiCalcCallback(void *gui);
int __fastcall GuiDrawCallback(void *gui);
int __fastcall GuiOverlayCallback(void *gui);

int GuiStageState::Initialize() {
    resource = AnmManager::PreloadAnm(5, "front.anm");
    if (resource == NULL) {
        g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    if (InitializeGuiResources(this) != 0)
        return -1;
    calcElem = g_Chain->CreateAndRegisterCalc(GuiCalcCallback, this, 0x1C);
    drawElem = g_Chain->CreateAndRegisterDraw(GuiDrawCallback, this, 0x32);
    chain58F4 = g_Chain->CreateAndRegisterDraw(GuiOverlayCallback, this, 0x2E);
    return 0;
}

GuiStageState *GuiStageState::Create() {
    GuiStageState *gui = new GuiStageState();
    if (gui->Initialize() != 0) {
        delete gui;
        return NULL;
    }
    return gui;
}

} // namespace th128
