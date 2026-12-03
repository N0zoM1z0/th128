#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include "Supervisor.hpp"

namespace th128 {

extern AnmSpriteViewport g_AnmPrimaryViewport;
extern int g_AnmViewportId;

int __fastcall DrawLayer31(AnmManager *manager)
{
    g_AnmSpriteViewport = &g_AnmPrimaryViewport;
    g_AnmPrimaryViewport.Set2DView();
    g_Supervisor.d3dDevice->SetViewport(&g_AnmSpriteViewport->viewport);
    g_AnmViewportId = 1;
    return manager->DrawVmGroup(31);
}

} // namespace th128
