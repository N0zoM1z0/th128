#include "SceneLayerDrawing.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "AnmDraw.hpp"
#include "Supervisor.hpp"

extern "C" {
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixTranslation(D3DMATRIX *, float, float, float);
__declspec(dllimport) th128::SceneVector *WINAPI D3DXVec3ProjectArray(
    th128::SceneVector *, UINT, const th128::SceneVector *, UINT,
    const D3DVIEWPORT9 *, const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *, UINT);
}

namespace th128 {

// The camera selection lies inside the supervisor object at 0x004D2E60.
struct SceneCameraSelection {
    unsigned char unknown000[0x554];
    SceneRenderCamera *camera;                  // +0x554 (0x004D33B4)
    int index;                                  // +0x558 (0x004D33B8)
};
struct SceneDrawCounters {
    int drawnObjects, culledObjects, drawnParts;
};
struct SceneAnmDrawState {
    unsigned char unknown000[0x4E9690];
    unsigned char sceneMode;
};

inline SceneDrawCounters &DrawCounters(SceneFlashOwner *scene) {
    return *reinterpret_cast<SceneDrawCounters *>(scene->unknown37EC);
}
inline SceneCameraSelection &CameraSelection() {
    return reinterpret_cast<SceneCameraSelection &>(g_Supervisor);
}
inline AnmFogState &LayerGraphics() {
    return *reinterpret_cast<AnmFogState *>(reinterpret_cast<unsigned char *>(&g_Supervisor) + 8);
}

struct SceneVectorValue : SceneVector {
    SceneVectorValue(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};
inline SceneVectorValue operator+(const SceneVector &a, const SceneVector &b) {
    return SceneVectorValue(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline SceneVectorValue operator-(const SceneVector &a, const SceneVector &b) {
    return SceneVectorValue(a.x - b.x, a.y - b.y, a.z - b.z);
}

int __fastcall CullSceneObject(const SceneObject *object, const SceneVector *instancePosition, float distanceSquared,
    const SceneRenderCamera *camera) {
    SceneVector worldPosition = *instancePosition + object->position;
    SceneVector cameraPosition = camera->offset + camera->pos;
    SceneVector corners[16];
    corners[0] = worldPosition - cameraPosition;
    float distance = corners[0].x * corners[0].x + corners[0].y * corners[0].y + corners[0].z * corners[0].z;
    if (distance > distanceSquared)
        return 1;
    SceneVector half = { object->size.x * 0.5f, object->size.y * 0.5f, object->size.z * 0.5f };
    corners[0].x = (float)(object->position.x + half.x);
    corners[0].y = (float)(object->position.y + half.y);
    corners[0].z = (float)(object->position.z + half.z);
    corners[1].x = (float)(object->position.x + half.x);
    corners[1].y = (float)(object->position.y + half.y);
    corners[1].z = object->position.z - half.z;
    corners[2].x = (float)(object->position.x + half.x);
    corners[2].y = object->position.y - half.y;
    corners[2].z = (float)(object->position.z + half.z);
    corners[3].x = (float)(object->position.x + half.x);
    corners[3].y = object->position.y - half.y;
    corners[3].z = object->position.z - half.z;
    corners[4].x = object->position.x - half.x;
    corners[4].y = (float)(object->position.y + half.y);
    corners[4].z = (float)(object->position.z + half.z);
    corners[5].x = object->position.x - half.x;
    corners[5].y = (float)(object->position.y + half.y);
    corners[5].z = object->position.z - half.z;
    corners[6].x = object->position.x - half.x;
    corners[6].y = object->position.y - half.y;
    corners[6].z = (float)(object->position.z + half.z);
    corners[7].x = object->position.x - half.x;
    corners[7].y = object->position.y - half.y;
    corners[7].z = object->position.z - half.z;
    corners[8].x = object->position.x;
    corners[8].y = object->position.y - half.y;
    corners[8].z = object->position.z - half.z;
    corners[9].x = object->position.x;
    corners[9].y = (float)(object->position.y + half.y);
    corners[9].z = object->position.z - half.z;
    corners[10].x = object->position.x;
    corners[10].y = object->position.y - half.y;
    corners[10].z = (float)(object->position.z + half.z);
    corners[11].x = object->position.x;
    corners[11].y = (float)(object->position.y + half.y);
    corners[11].z = (float)(object->position.z + half.z);
    corners[12].x = object->position.x;
    corners[12].y = object->position.y - half.y;
    corners[12].z = object->position.z;
    corners[13].x = object->position.x;
    corners[13].y = (float)(object->position.y + half.y);
    corners[13].z = object->position.z;
    corners[14].x = object->position.x;
    corners[14].y = object->position.y - half.y;
    corners[14].z = (float)(object->position.z - half.z * 0.5f);
    corners[15].x = object->position.x;
    corners[15].y = (float)(object->position.y + half.y);
    corners[15].z = (float)(half.z * 0.5f + object->position.z);
    D3DMATRIX world;
    world._12 = world._13 = world._14 = world._21 = world._23 = world._24 =
        world._31 = world._32 = world._34 = world._41 = world._42 = world._43 = 0.0f;
    world._11 = world._22 = world._33 = world._44 = 1.0f;
    D3DXMatrixTranslation(&world, instancePosition->x, instancePosition->y, instancePosition->z);
    SceneVector projected[16];
    D3DXVec3ProjectArray(projected, sizeof(SceneVector), corners, sizeof(SceneVector),
        &camera->viewport, &camera->projectionMatrix, &camera->viewMatrix, &world, 16);
    float minX = 520.0f, minY = 472.0f, maxX = 120.0f, maxY = 8.0f;
    for (int i = 0; i < 16; ++i) {
        if (projected[i].z >= 0.0f && projected[i].z <= 1.0f) {
            if (projected[i].x < minX) minX = projected[i].x;
            if (projected[i].x > maxX) maxX = projected[i].x;
            if (projected[i].y < minY) minY = projected[i].y;
            if (projected[i].y > maxY) maxY = projected[i].y;
        }
    }
    if (maxX >= 128.0f && minX <= 512.0f && maxY >= 16.0f && minY <= 464.0f)
        return 0;
    return 1;
}

int __stdcall DrawSceneLayer(SceneFlashOwner *scene, int layer) {
    SceneInstance *instance = reinterpret_cast<SceneInstance *>(scene->stageInstances);
    BOOL zWriteEnabled = TRUE;
    CameraSelection().camera = reinterpret_cast<SceneRenderCamera *>(&g_SceneCamera);
    CameraSelection().camera->Apply3DView();
    LayerGraphics().device->SetViewport(&CameraSelection().camera->viewport);
    CameraSelection().index = 2;
    reinterpret_cast<SceneAnmDrawState *>(g_AnmManager)->sceneMode = 1;
    for (; instance->objectIndex >= 0; ++instance) {
        SceneObject *object = reinterpret_cast<SceneObject *>(scene->stageObjects[instance->objectIndex]);
        if (object->layer != layer)
            continue;
        SceneVector position;
        position.x = instance->position.x;
        position.y = instance->position.y;
        position.z = instance->position.z;
        if (CullSceneObject(object, &position, scene->cameraDistanceSquared,
                reinterpret_cast<const SceneRenderCamera *>(&g_SceneCamera)) != 0) {
            ++DrawCounters(scene).culledObjects;
            instance->flags &= ~1u;
            continue;
        }
        object->flags |= 2;
        for (SceneObjectPart *part = reinterpret_cast<SceneObjectPart *>(object + 1);
             part->type >= 0;
             part = reinterpret_cast<SceneObjectPart *>(reinterpret_cast<unsigned char *>(part) + part->size)) {
            AnmVm *vm = &static_cast<AnmVm *>(scene->backgroundData)[part->vmIndex];
            if (part->type != 0)
                continue;
            if ((vm->flags & 0x1F000000u) >= 0x04000000u) {
                vm->position.x = part->position.x + instance->position.x;
                vm->position.y = part->position.y + instance->position.y;
                vm->position.z = part->position.z + instance->position.z;
                if (part->width != 0.0f) {
                    vm->scaleX = part->width / vm->anmFileEntry->spriteWidth;
                    vm->flags |= 8;
                }
                if (part->height != 0.0f) {
                    vm->scaleY = part->height / vm->anmFileEntry->spriteHeight;
                    vm->flags |= 8;
                }
            }
            if (((vm->flags >> 24) & 0x1Fu) == 8) {
                if (LayerGraphics().enabled != 1) {
                    g_AnmManager->FlushSpriteBatch();
                    LayerGraphics().enabled = 1;
                    LayerGraphics().device->SetRenderState(D3DRS_FOGENABLE, TRUE);
                }
            } else if (LayerGraphics().enabled != 0) {
                g_AnmManager->FlushSpriteBatch();
                LayerGraphics().enabled = 0;
                LayerGraphics().device->SetRenderState(D3DRS_FOGENABLE, FALSE);
            }
            if (((vm->flags >> 12) & 1u) != 0 && zWriteEnabled) {
                g_AnmManager->FlushSpriteBatch();
                LayerGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                zWriteEnabled = FALSE;
            } else if (((vm->flags >> 12) & 1u) == 0 && !zWriteEnabled) {
                g_AnmManager->FlushSpriteBatch();
                LayerGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
                zWriteEnabled = TRUE;
            }
            vm->Draw(g_AnmManager);
            ++DrawCounters(scene).drawnParts;
        }
        instance->flags |= 1u;
        ++DrawCounters(scene).drawnObjects;
    }
    if (!zWriteEnabled) {
        g_AnmManager->FlushSpriteBatch();
        LayerGraphics().device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    return 0;
}
}
