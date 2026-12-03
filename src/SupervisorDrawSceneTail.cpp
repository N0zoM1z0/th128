#include "AnmManager.hpp"
#include "SceneSecondaryDraw.hpp"
#include "Supervisor.hpp"

namespace th128 {

extern IDirect3DSurface9 *g_SceneRenderTarget;
extern IDirect3DSurface9 *g_SceneCompositeTarget;
extern DWORD g_LfcClearColor;
extern AnmVm *g_StartupVm;
extern AnmVm *g_SecondaryCompositeVm;
extern AnmVm *g_FinalCompositeVm;
extern void (*g_CompositeFirstHook)();
extern void (*g_CompositeSecondHook)();

struct SupervisorDefaultCameraView
{
    unsigned char unknown0[0x20C];
    SceneRenderCamera camera;
};

int __fastcall ClearSceneCompositeTarget(void *)
{
    if (g_SceneRenderTarget != NULL)
    {
        g_AnmManager->FlushSpriteBatch();
        g_Supervisor.d3dDevice->SetRenderTarget(0, g_SceneCompositeTarget);
        g_Supervisor.d3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, g_LfcClearColor, 1.0f, 0);
    }
    return 1;
}

int __fastcall ResetSceneViewOffset(void *)
{
    g_AnmManager->FlushSpriteBatch();
    SceneRenderCamera &camera = reinterpret_cast<SupervisorDefaultCameraView &>(g_Supervisor).camera;
    camera.viewOffsetY = camera.viewOffsetX = 0.0f;
    return 1;
}

int __fastcall DrawSceneCompositeFirst(void *)
{
    if (g_SceneRenderTarget != NULL)
    {
        g_Supervisor.d3dDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        g_StartupVm->Draw(g_AnmManager);
        g_AnmManager->DrawVmGroup(29);
        g_AnmManager->FlushSpriteBatch();
        if (g_CompositeFirstHook != NULL)
            g_CompositeFirstHook();
    }
    return 1;
}

int __fastcall DrawSceneCompositeSecond(void *)
{
    if (g_SceneRenderTarget != NULL)
    {
        g_Supervisor.d3dDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        g_SecondaryCompositeVm->Draw(g_AnmManager);
        g_AnmManager->DrawVmGroup(30);
        g_AnmManager->FlushSpriteBatch();
        if (g_CompositeSecondHook != NULL)
            g_CompositeSecondHook();
    }
    return 1;
}

int __fastcall DrawSceneCompositeFinal(void *)
{
    if (g_SceneRenderTarget != NULL)
    {
        g_FinalCompositeVm->Draw(g_AnmManager);
        g_FinalCompositeVm->color = 0xFFFFFFFFu;
        g_AnmManager->FlushSpriteBatch();
    }
    return 1;
}
}
