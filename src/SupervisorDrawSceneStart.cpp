#include "AnmManager.hpp"
#include "SceneSecondaryDraw.hpp"
#include "Supervisor.hpp"

namespace th128 {

extern IDirect3DSurface9 *g_SceneRenderTarget;
extern int g_LfcViewportX;
extern int g_LfcViewportY;
extern int g_LfcViewportW;
extern int g_LfcViewportH;
extern DWORD g_LfcClearColor;

struct SupervisorFrameStartView
{
    unsigned char unknown0[8];
    IDirect3DDevice9 *device;
    unsigned char unknownC[0x31C - 0xC];
    SceneRenderCamera camera;
    unsigned char unknown434[0x54C - 0x434];
    SceneRenderCamera *currentCamera;
    int currentCameraIndex;
};

struct FrameStartRenderCache
{
    unsigned char unknown0[0x4E9688];
    void *texture;
    unsigned char blendMode;
    unsigned char unknown4E968D;
    unsigned char vertexFormatMode;
    unsigned char unknown4E968F;
    unsigned char unknown4E9690;
    unsigned char unknown4E9691;
    unsigned char samplerPointFilter;
    unsigned char textureStageState;
    void *textureTransformFile;
};

int __fastcall DrawSceneFrameStart(void *arg)
{
    SupervisorFrameStartView *state = static_cast<SupervisorFrameStartView *>(arg);
    if (g_SceneRenderTarget != NULL)
    {
        g_Supervisor.d3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFFFFFFFFu, 1.0f, 0);
        g_Supervisor.d3dDevice->SetRenderTarget(0, g_SceneRenderTarget);
        D3DRECT rect[1];
        rect[0].x1 = g_LfcViewportX;
        rect[0].y1 = g_LfcViewportY;
        rect[0].x2 = g_LfcViewportX + g_LfcViewportW;
        rect[0].y2 = g_LfcViewportY + g_LfcViewportH;
        g_Supervisor.d3dDevice->Clear(1, rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, g_LfcClearColor, 1.0f, 0);
    }
    else
    {
        g_Supervisor.d3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, g_LfcClearColor, 1.0f, 0);
    }

    AnmManager *manager = g_AnmManager;
    FrameStartRenderCache *cache = reinterpret_cast<FrameStartRenderCache *>(manager);
    manager->viewOffsetX = manager->viewOffsetY = 0.0f;
    cache->textureTransformFile = NULL;
    cache->texture = NULL;
    manager->colorModulationEnabled = 0;
    cache->blendMode = 7;
    cache->unknown4E968D = 0xFF;
    cache->unknown4E968F = 0xFF;
    cache->unknown4E9690 = 0xFF;
    *reinterpret_cast<DWORD *>(manager->colorModulation) = 0x80808080u;
    cache->samplerPointFilter = 0xFF;
    cache->textureStageState = 0xFF;
    cache->vertexFormatMode = 0xFF;
    state->currentCamera = &state->camera;
    state->currentCamera->Apply3DView();
    state->device->SetViewport(&state->currentCamera->viewport);
    state->currentCameraIndex = 1;
    return 1;
}
}
