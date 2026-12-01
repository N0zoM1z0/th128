#include "SceneSecondaryDraw.hpp"
#include "AnmManager.hpp"
#include "AnmDraw.hpp"
#include "Supervisor.hpp"
#include <d3d9.h>

extern "C" {
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *,
    const th128::SceneVector *, const th128::SceneVector *, const th128::SceneVector *);
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(
    D3DMATRIX *, float, float, float, float);
__declspec(dllimport) th128::SceneVector *WINAPI D3DXVec3Normalize(
    th128::SceneVector *, const th128::SceneVector *);
}

namespace th128 {

extern SceneRenderCamera *g_SceneCurrentCamera;
extern int g_SceneCurrentCameraIndex;
inline AnmFogState &SceneGraphics() {
    return *reinterpret_cast<AnmFogState *>(reinterpret_cast<unsigned char *>(&g_Supervisor) + 8);
}
extern int __stdcall DrawSceneLayer(SceneFlashOwner *scene, int layer);

inline SceneVector CrossSceneVectors(const SceneVector &a, const SceneVector &b) {
    SceneVector result = { a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    return result;
}

void SceneRenderCamera::Apply3DView() {
    if (g_AnmManager != NULL)
        g_AnmManager->FlushSpriteBatch();
    float target[3] = { pos.x + at.x, pos.y + at.y, pos.z + at.z };
    float eye[3] = { offset.x + pos.x, offset.y + pos.y, offset.z + pos.z };
    D3DXMatrixLookAtLH(&viewMatrix, reinterpret_cast<const SceneVector *>(eye),
        reinterpret_cast<const SceneVector *>(target), &up);
    float aspect = (float)viewport.Width / (float)viewport.Height;
    D3DXMatrixPerspectiveFovLH(&projectionMatrix, fieldOfView, aspect, 30.0f, 1800.0f);
    SceneGraphics().device->SetTransform(D3DTS_VIEW, &viewMatrix);
    SceneGraphics().device->SetTransform(D3DTS_PROJECTION, &projectionMatrix);
    right = CrossSceneVectors(at, up);
    D3DXVec3Normalize(&right, &right);
    AnmManager *manager = g_AnmManager;
    if (manager != NULL) {
        manager->viewOffsetX = viewOffsetX;
        manager->viewOffsetY = viewOffsetY;
    }
}

int __fastcall SceneSecondaryDrawCallback(void *scene) {
    return DrawSceneSecondary(static_cast<SceneFlashOwner *>(scene));
}

int __stdcall DrawSceneSecondary(SceneFlashOwner *scene) {
    if ((scene->flags & 8u) != 0)
        goto Finish;
    if ((scene->flags & 4u) == 0 || scene->timer.current < 60) {
        g_AnmManager->FlushSpriteBatch();
        scene->camera.viewOffsetX = g_SceneCamera.viewOffsetX;
        scene->camera.viewOffsetY = g_SceneCamera.viewOffsetY;
        g_SceneCamera = scene->camera;
        g_SceneCurrentCamera = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera);
        g_SceneCurrentCamera->Apply3DView();
        SceneGraphics().device->SetViewport(&g_SceneCurrentCamera->viewport);
        g_SceneCurrentCameraIndex = 2;
        if (SceneGraphics().enabled != 0) {
            g_AnmManager->FlushSpriteBatch();
            SceneGraphics().enabled = 0;
            SceneGraphics().device->SetRenderState(D3DRS_FOGENABLE, 0);
        }
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        g_AnmManager->DrawVmGroup(27);
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        g_AnmManager->DrawVmGroup(28);
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        DWORD fogColor = reinterpret_cast<SceneRenderCamera *>(&scene->camera)->fogColor;
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_FOGCOLOR, fogColor);
        DWORD fogStart = reinterpret_cast<SceneRenderCamera *>(&scene->camera)->fogStart;
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_FOGSTART, fogStart);
        DWORD fogEnd = reinterpret_cast<SceneRenderCamera *>(&scene->camera)->fogEnd;
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_FOGEND, fogEnd);
    }
    if ((scene->flags & 4u) != 0 && scene->timer.current >= 30)
        reinterpret_cast<unsigned char *>(&scene->backgroundColor)[3] = 0;
    if ((scene->flags & 1u) != 0) {
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        if (SceneGraphics().enabled != 1) {
            g_AnmManager->FlushSpriteBatch();
            SceneGraphics().enabled = 1;
            SceneGraphics().device->SetRenderState(D3DRS_FOGENABLE, 1);
        }
        DrawSceneLayer(scene, 8);
        DrawSceneLayer(scene, 9);
        DrawSceneLayer(scene, 10);
        DrawSceneLayer(scene, 11);
        g_AnmManager->FlushSpriteBatch();
    }
    {
        // This manager remains live across the timer update.
        AnmManager *manager = g_AnmManager;
        manager->colorModulationEnabled = 0;
        *reinterpret_cast<unsigned int *>(manager->colorModulation) = 0x80808080u;
        if (scene->overlayUpdated != 0) {
            manager->colorModulationEnabled = 1;
            *reinterpret_cast<unsigned int *>(manager->colorModulation) = 0xFF404040u;
        }
        if (scene->timer.current > 0) {
            scene->timer.Add(-1.0f);
            if (scene->timer.current <= 0) {
                reinterpret_cast<unsigned char *>(&scene->backgroundColor)[3] = 0xFF;
                if ((scene->flags & 2u) != 0)
                    scene->flags |= 8u;
                scene->flags &= ~6u;
                scene->backgroundColor = 0x00FFFFFFu;
            }
        }
        manager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        g_AnmManager->FlushSpriteBatch();
        SceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        if (SceneGraphics().enabled != 0) {
            g_AnmManager->FlushSpriteBatch();
            SceneGraphics().enabled = 0;
            SceneGraphics().device->SetRenderState(D3DRS_FOGENABLE, 0);
        }
    }
Finish:
    return 1;
}
}
