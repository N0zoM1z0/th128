#include "SceneFlash.hpp"
#include "EndingMeshHelpers.hpp"
#include "CardInf.hpp"
#include "Rng.hpp"
#include "AngleMath.hpp"
#include "CleanWaveA.hpp"
#include <math.h>

extern "C" __declspec(dllimport) th128::Zc2Vec3 *__stdcall D3DXVec3Normalize(
    th128::Zc2Vec3 *out, const th128::Zc2Vec3 *source);

namespace th128 {
// Physical mesh view shared with EndingMeshHelpers. Original type/TU identity
// is provisional; the scene's cleanup still uses StageBgMini's reviewed API.
struct SceneMesh : EndMesh {
    void SetRectangle(float x, float y, float width, float height);
    void CopyPairs();
    void Hide();
};

extern int __stdcall ExecuteSceneScript(SceneFlashOwner *scene);
extern Rng g_SceneCalcRng;

void SceneMesh::CopyPairs() {
    if (cols == 0)
        return;
    EndMeshVert *v = verts;
    for (int i = 0; i < cols - 1; ++i) {
        EndMeshVert *dst = static_cast<EndMeshVert *>(vms[i]->extraData);
        for (int j = 0; j < rows; ++j) {
            dst[0] = v[0];
            dst[1] = v[rows];
            dst += 2;
            ++v;
        }
    }
}

void SceneMesh::Hide() {
    for (int i = 0; i < cols - 1; ++i)
        vms[i]->flags4B0 &= ~2u;
}

void SceneMesh::SetRectangle(float x, float y, float width, float height) {
    if (cols == 0)
        return;
    EndVec3 position;
    position.x = (float)(x + 192.0 + 128.0);
    float originY = (float)(y + 16.0);
    position.y = originY;
    position.z = 0.0f;
    float stepX = width / (int)((unsigned int)cols - 1u);
    float stepY = height / (int)((unsigned int)rows - 1u);
    EndVec3 *p = positions;
    EndMeshVert *v = verts;
    for (int i = 0; i < cols; ++i) {
        for (int j = 0; j < rows; ++j, ++p, ++v) {
            *p = position;
            v->pos = position;
            v->u = (float)(p->x / 640.0);
            v->v = (float)(p->y / 480.0);
            if (v->u < 0.0f) v->u = 0.0f;
            if (v->v < 0.0f) v->v = 0.0f;
            v->color = 0xFFFFFFFFu;
            v->rhw = 1.0f;
            position.y += stepY;
        }
        position.y = originY;
        position.x += stepX;
    }
    CopyPairs();
}

int SceneFlashOwner::UpdateBackgroundObjects() {
    for (int i = 0; i < reinterpret_cast<CwaBgHeader *>(stageData)->count; ++i) {
        CwaBgObj *object = reinterpret_cast<CwaBgObj *>(stageObjects[i]);
        if ((object->flags & 1) == 0)
            continue;
        int alive = 0;
        for (CwaBgPart *part = &object->firstPart; part->type >= 0;
             part = reinterpret_cast<CwaBgPart *>(reinterpret_cast<char *>(part) + part->size)) {
            AnmVm *vm = &static_cast<AnmVm *>(backgroundData)[part->vmIndex];
            vm->Update();
            if (vm->scriptDataOffsetCopy != 0)
                ++alive;
        }
        if (alive == 0)
            object->flags &= ~1u;
    }
    return 0;
}

int SceneFlashOwner::Calc() {
    if ((flags & 8u) != 0)
        return 1;
    if ((flags & 4u) != 0 && timer.current >= 60)
        return 1;
    camera.viewOffsetX = 0.0f;
    camera.viewOffsetY = 0.0f;
    Zc2Vec3 relative(0.0f, 0.0f, 0.0f);
    float displacement[3];
    camera.extraOffset = relative;
    D3DXVec3Normalize(&camera.direction, &camera.at);
    backgroundColor = 0x808080u;
    if ((flags & 4u) == 0 || timer.current < 30) {
        UpdateBackgroundObjects();
        ExecuteSceneScript(this);
        for (int i = 0; i < 8; ++i)
            worldVms[i].vm.Update();
        if (overlayUpdated != 0) {
            float savedSpeed = g_TimeScale;
            g_TimeScale = 1.0f;
            overlayVms[0].vm.Update();
            overlayVms[1].vm.Update();
            overlayVms[2].vm.Update();
            g_TimeScale = savedSpeed;
        }
    }
    overlayUpdated = 0;
    g_SceneCamera = camera;
    if (background == NULL)
        goto Finish;
    if (g_CardInf != NULL && (g_CardInf->flags & 1u) != 0) {
        reinterpret_cast<SceneMesh *>(background)->Hide();
        goto Finish;
    }
    {
        SceneMesh *mesh = reinterpret_cast<SceneMesh *>(background);
        for (int i = 0; i < mesh->cols - 1; ++i)
            mesh->vms[i]->flags4B0 |= 2u;
        ScenePhase angles = phase;
        EndVec3 *p = reinterpret_cast<SceneMesh *>(background)->positions;
        if (distortionMode == 1) {
            reinterpret_cast<SceneMesh *>(background)->SetRectangle(-192.0f, 0.0f, 384.0f, 128.0f);
            EndMeshVert *v = reinterpret_cast<SceneMesh *>(background)->verts;
            for (int i = 0; i < reinterpret_cast<SceneMesh *>(background)->cols; ++i) {
                for (int j = 0; j < reinterpret_cast<SceneMesh *>(background)->rows; ++j) {
                    unsigned char *color = reinterpret_cast<unsigned char *>(&v->color);
                    color[3] = 0xC0;
                    float radius = (float)(24.0 - (j * 24.0) / (reinterpret_cast<SceneMesh *>(background)->rows - 1));
                    displacement[0] = radius * sinf(angles.x);
                    displacement[1] = radius * sinf(angles.y);
                    if (i != 0 && j != 0 &&
                        i != reinterpret_cast<SceneMesh *>(background)->cols - 1 &&
                        j != reinterpret_cast<SceneMesh *>(background)->rows - 1) {
                        v->pos.x += displacement[0];
                        v->pos.y += displacement[1];
                        v->pos.z = 0.0f;
                        p->z = 0.0f;
                    }
                    angles.x = NormalizeAngle((float)(angles.x + 0.6684240102767944));
                    ++p;
                    ++v;
                }
                angles.y = NormalizeAngle((float)(angles.y - 1.4959965944290161));
            }
            phase.x = NormalizeAngle((float)(phase.x + 0.04908738657832146));
            phase.y = NormalizeAngle((float)(phase.y + 0.039269909262657166));
        } else if (distortionMode == 2) {
            float radius = currentRadius;
            if (minimumRadius < currentRadius)
                currentRadius = (float)(currentRadius - 2.0);
            reinterpret_cast<SceneMesh *>(background)->SetRectangle(
                -radius, (float)(224.0 - radius), (float)(radius * 2.0), (float)(radius * 2.0));
            EndMeshVert *v = reinterpret_cast<SceneMesh *>(background)->verts;
            for (int i = 0; i < reinterpret_cast<SceneMesh *>(background)->cols; ++i) {
                for (int j = 0; j < reinterpret_cast<SceneMesh *>(background)->rows; ++j) {
                    double radiusSquared = radius * radius;
                    relative.x = (float)(p->x - 224.0);
                    relative.y = (float)(p->y - 240.0);
                    // Retain the observed carried Z value of the planar grid.
                    relative.z = p->z - relative.z;
                    displacement[0] = relative.x;
                    displacement[1] = relative.y;
                    displacement[2] = relative.z;
                    float distanceSquared = relative.x * relative.x + relative.y * relative.y;
                    float weight = (float)(radiusSquared - distanceSquared);
                    unsigned char *color = reinterpret_cast<unsigned char *>(&v->color);
                    if (weight >= 0.0f) {
                        weight = (float)(weight / radiusSquared);
                        v->color = 0xFFFFFFFFu;
                        color[3] = 0x60;
                        color[2] = (unsigned char)(int)(255.0 - weight * (255 - color[2]));
                        color[1] = (unsigned char)(int)(255.0 - (255 - color[1]) * weight);
                        color[0] = (unsigned char)(int)(255.0 - (255 - color[0]) * weight);
                        float scale = (float)(weight * 32.0);
                        D3DXVec3Normalize(reinterpret_cast<Zc2Vec3 *>(displacement), reinterpret_cast<const Zc2Vec3 *>(displacement));
                        displacement[0] *= scale;
                        displacement[1] *= scale;
                        displacement[2] *= scale;
                        displacement[0] = (float)(sinf(angles.x) * weight * 8.0 + displacement[0]);
                        displacement[1] = (float)(sinf(angles.y) * weight * 8.0 + displacement[1]);
                        v->pos.x += displacement[0];
                        v->pos.y += displacement[1];
                        v->pos.z = 0.0f;
                        p->z = 0.0f;
                    } else {
                        color[3] = 0;
                    }
                    angles.x = NormalizeAngle((float)(angles.x + 1.5707963705062866));
                    angles.y = NormalizeAngle((float)(angles.x - 0.6981317400932312));
                    ++p;
                    ++v;
                }
            }
            phase.x = NormalizeAngle((float)(phase.x + 0.04908738657832146));
            float randomFraction = (float)((float)g_SceneCalcRng.GetU32() * (1.0 / 4294967296.0));
            float step = (float)(randomFraction * 3.1415927410125732 / 40.0 + 0.039269909262657166);
            phase.y = NormalizeAngle(phase.y + step);
        }
    }
Finish:
    ++unknown3814;
    return 1;
}
}
