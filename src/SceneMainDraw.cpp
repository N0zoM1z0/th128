#include "SceneLayerDrawing.hpp"
#include "AnmViewport.hpp"
#include "AnmDraw.hpp"
#include "Supervisor.hpp"
#include <string.h>

namespace th128 {
extern SceneRenderCamera *g_SceneCurrentCamera;
extern int g_SceneCurrentCameraIndex;

// Physical counter/flag view. Original class and TU identity remain unproved.
struct SceneMainDrawState {
    unsigned char unknown000[0x37EC];
    int drawnObjects, culledObjects, drawnParts;
    unsigned int flags;
};
typedef char SceneMainStateFlagsOffset[
    (offsetof(SceneMainDrawState, flags) == offsetof(SceneFlashOwner, flags)) ? 1 : -1];

inline AnmFogState &MainSceneGraphics() {
    return *reinterpret_cast<AnmFogState *>(reinterpret_cast<unsigned char *>(&g_Supervisor) + 8);
}

int SceneFlashOwner::Draw() {
    if ((flags & 8u) != 0)
        goto Finish;
    if ((flags & 4u) == 0 || timer.current < 60) {
        g_AnmManager->FlushSpriteBatch();
        camera.viewOffsetX = g_SceneCamera.viewOffsetX;
        camera.viewOffsetY = g_SceneCamera.viewOffsetY;
        g_SceneCamera = camera;
        g_SceneCurrentCamera = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera);
        g_SceneCurrentCamera->Apply3DView();
        MainSceneGraphics().device->SetViewport(&g_SceneCurrentCamera->viewport);
        g_SceneCurrentCameraIndex = 2;
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        DWORD fogColor = reinterpret_cast<SceneRenderCamera *>(&camera)->fogColor;
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_FOGCOLOR, fogColor);
        DWORD fogStart = reinterpret_cast<SceneRenderCamera *>(&camera)->fogStart;
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_FOGSTART, fogStart);
        DWORD fogEnd = reinterpret_cast<SceneRenderCamera *>(&camera)->fogEnd;
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_FOGEND, fogEnd);
        const D3DVIEWPORT9 &viewport = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera)->viewport;
        if ((flags & 4u) != 0 && (int)unknown3814 < 34) {
            D3DRECT rect;
            rect.x1 = viewport.X;
            rect.y1 = viewport.Y;
            rect.x2 = viewport.X + viewport.Width;
            rect.y2 = viewport.Y + viewport.Height;
            MainSceneGraphics().device->Clear(1, &rect,
                D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        } else {
            D3DRECT rect;
            rect.x1 = viewport.X;
            rect.y1 = viewport.Y;
            rect.x2 = viewport.X + viewport.Width;
            rect.y2 = viewport.Y + viewport.Height;
            MainSceneGraphics().device->Clear(1, &rect,
                D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                reinterpret_cast<SceneRenderCamera *>(&camera)->fogColor, 1.0f, 0);
        }
    }
    if ((flags & 4u) != 0) {
        if (timer.current < 30) {
            Ow10ScreenEffect *effect = new Ow10ScreenEffect;
            if (effect != NULL) {
                memset(effect, 0, sizeof(*effect));
                effect->flags |= 2u;
                effect->alpha = 0xFF;
                effect->calcElem = g_Chain->CreateAndRegisterCalcImmediate(Ow10FadeCalc, effect, 15);
                effect->drawElem = g_Chain->CreateAndRegisterDrawImmediate(Ow10FadeDrawA, effect, 11);
                effect->calcElem->onDeletion = Ow10EffectDeleted;
                if (!effect->timer.initialized) {
                    effect->timer.currentF = 0.0f;
                    effect->timer.current = 0;
                    effect->timer.previous = -999999;
                    effect->timer.gameSpeed = &g_TimeScale;
                    effect->timer.initialized = 1;
                }
                effect->timer.currentF = 0.0f;
                effect->timer.current = 0;
                effect->timer.previous = -1;
                effect->type = 3;
                effect->duration = 30;
                effect->param20 = 0;
                effect->param24 = 0;
                effect->param28 = 0;
            }
            flags |= 1u;
            ZunTimer *fadeTimer = &timer;
            if (!fadeTimer->initialized) {
                fadeTimer->currentF = 0.0f;
                fadeTimer->current = 0;
                fadeTimer->previous = -999999;
                fadeTimer->gameSpeed = &g_TimeScale;
                fadeTimer->initialized = 1;
            }
            fadeTimer->current = 1;
            fadeTimer->previous = 0;
            fadeTimer->currentF = 1.0f;
        } else {
            reinterpret_cast<unsigned char *>(&backgroundColor)[3] = 0;
            flags &= ~1u;
        }
    }
    {
        AnmManager *manager = g_AnmManager;
        if (reinterpret_cast<unsigned char *>(&backgroundColor)[3] != 0) {
            unsigned int color = backgroundColor;
            manager->colorModulationEnabled = 1;
            *reinterpret_cast<unsigned int *>(manager->colorModulation) = color;
            reinterpret_cast<unsigned char *>(&backgroundColor)[3] = 0;
        }
        SceneMainDrawState *drawState = reinterpret_cast<SceneMainDrawState *>(this);
        drawState->drawnObjects = 0;
        drawState->culledObjects = 0;
        drawState->drawnParts = 0;
        if ((drawState->flags & 1u) != 0) {
            if (worldVms[0].vm.anmFileEntry != NULL) {
                g_SceneCurrentCamera = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera);
                reinterpret_cast<AnmSpriteViewport *>(&g_SceneCamera)->Set2DView();
                MainSceneGraphics().device->SetViewport(&g_SceneCurrentCamera->viewport);
                g_SceneCurrentCameraIndex = 2;
                MainSceneGraphics().Disable();
                g_AnmManager->FlushSpriteBatch();
                g_AnmManager->FlushSpriteBatch();
                MainSceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                for (int i = 0; i < 8; ++i) {
                    if (worldVms[i].vm.anmFileEntry != NULL)
                        worldVms[i].vm.Draw(g_AnmManager);
                }
                g_AnmManager->FlushSpriteBatch();
                MainSceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
                g_SceneCurrentCamera = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera);
                g_SceneCurrentCamera->Apply3DView();
                MainSceneGraphics().device->SetViewport(&g_SceneCurrentCamera->viewport);
                manager = g_AnmManager;
                g_SceneCurrentCameraIndex = 2;
            }
            if (MainSceneGraphics().enabled != 1) {
                manager->FlushSpriteBatch();
                MainSceneGraphics().enabled = 1;
                MainSceneGraphics().device->SetRenderState(D3DRS_FOGENABLE, TRUE);
            }
            DrawSceneLayer(this, 0);
            DrawSceneLayer(this, 1);
            DrawSceneLayer(this, 2);
            DrawSceneLayer(this, 3);
            DrawSceneLayer(this, 4);
            DrawSceneLayer(this, 5);
            DrawSceneLayer(this, 6);
            DrawSceneLayer(this, 7);
            g_AnmManager->FlushSpriteBatch();
            manager = g_AnmManager;
            if (scriptStopped != 0)
                ++scriptStopped;
        }
        manager->colorModulationEnabled = 0;
        *reinterpret_cast<unsigned int *>(manager->colorModulation) = 0x80808080u;
        if (overlayUpdated != 0) {
            manager->colorModulationEnabled = 1;
            *reinterpret_cast<unsigned int *>(manager->colorModulation) = 0xFF404040u;
        }
        manager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        g_AnmManager->FlushSpriteBatch();
        MainSceneGraphics().device->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    }
Finish:
    return 1;
}
}
