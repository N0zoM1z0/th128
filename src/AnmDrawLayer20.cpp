#include "AnmManager.hpp"
#include "ScreenFadeWave.hpp"

namespace th128 {

int __fastcall DrawLayer20(AnmManager *manager)
{
    AnmManager *globalManager = g_AnmManager;
    g_SfwShakeX = 0.0f;
    g_SfwShakeY = 0.0f;
    globalManager->viewOffsetX = 0.0f;
    globalManager->viewOffsetY = 0.0f;
    return manager->DrawVmGroup(20);
}

} // namespace th128
