#include "SceneRingEffect.hpp"
#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AngleMath.hpp"
#include <math.h>
namespace th128 {
// The target uses FSINCOS. Keep a natural implementation as a codegen frontier.
__declspec(noinline) void SceneRingPoint::SetPolar(float angle, float radius) {
    x = (float)(cos((double)angle) * (double)radius);
    y = (float)(sin((double)angle) * (double)radius);
}
int __fastcall SceneRingEffectUpdate(AnmVm *vm) {
    SceneRingEffectData *data = static_cast<SceneRingEffectData *>(vm->extraData);
    int current = data->timer.current;
    if (current < 16) {
        if (current != data->timer.previous) {
            for (int i = 0; i < current; ++i) {
                if (data->colors[i].bytes[3] >= 16)
                    data->colors[i].bytes[3] -= 16;
                else
                    data->colors[i].bytes[3] = 0;
            }
            float random = (float)((float)g_SceneRingRng.GetU32() * (1.0 / 4294967296.0));
            float radius = (float)(random * 8.0 + 8.0);
            data->points[current].SetPolar(data->angle, radius);
            data->points[current].x += data->points[current - 1].x;
            data->points[current].y += data->points[current - 1].y;
            float signedRandom = (float)((float)g_SceneRingRng.GetU32() * (2.0 / 4294967296.0) - 1.0);
            float offset = (float)(signedRandom * 3.1415927410125732421875);
            offset = (float)(offset / 10.0);
            data->angle = ::AddAngles(data->angle, offset);
        }
        data->timer.previous = data->timer.current;
        float *speed = data->timer.gameSpeed;
        if (*speed > 0.9900000095367431640625 && *speed < 1.01f) {
            ++data->timer.current;
            data->timer.currentF = (float)(data->timer.currentF + 1.0);
        } else {
            const float next = *speed + data->timer.currentF;
            data->timer.currentF = next;
            data->timer.current = (int)next;
        }
        return 0;
    }
    return 1;
}
int __fastcall SceneRingEffectDraw(AnmVm *vm) {
    SceneRingEffectData *data = static_cast<SceneRingEffectData *>(vm->extraData);
    AnmDrawLeaf::ApplyState(vm, g_AnmManager);
    DrawSceneRingLine(
        reinterpret_cast<Aw3Vec2 *>(data->points),
        reinterpret_cast<unsigned int *>(data->colors), data->timer.current);
    return 0;
}
}

namespace th128 {
int DrawSceneRingLine(const Aw3Vec2 *points, const unsigned int *colors, int count) {
    Aw3AnmManager *mgr = g_Aw3AnmManager;
    Aw3Vertex *v = mgr->vertexCursor;
    if ((unsigned char *)v + count * sizeof(Aw3Vertex) + sizeof(Aw3Vertex) >= (unsigned char *)&mgr->vertexCursor) {
        return 0;
    }
    for (int i = 0; i < count; ++i) {
        v->x = points->x;
        v->y = points->y;
        v->z = 0.0f;
        v->rhw = 1.0f;
        v->diffuse = *colors;
        ++v;
        ++points;
        ++colors;
    }
    if (g_Aw3AnmManager->alphaOpState != 0) {
        g_Aw3D3dDevice->SetTextureStageState(0, 4, 3);
        g_Aw3D3dDevice->SetTextureStageState(0, 1, 3);
        g_Aw3AnmManager->alphaOpState = 0;
    }
    if (mgr->colorOpState != 1) {
        g_Aw3D3dDevice->SetTextureStageState(0, 6, 0);
        g_Aw3D3dDevice->SetTextureStageState(0, 3, 0);
        mgr->colorOpState = 1;
    }
    g_Aw3D3dDevice->SetFVF(0x44);
    g_Aw3D3dDevice->DrawPrimitiveUP(3, --count, mgr->vertexCursor, 0x14);
    mgr->vertexCursor += count + 1;
    ++mgr->drawCallCount;
    return 0;
}

}
