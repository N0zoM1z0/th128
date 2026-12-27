#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include <math.h>

extern float g_AnmProjectedFogStart;   // 0x004D3168
extern ZunVec3 g_AnmProjectedFogColor; // 0x004D3170, B/G/R as floats
extern ZunVec3 g_AnmWorldFogEye;       // 0x004D306C

extern "C" {
__declspec(dllimport) float *__stdcall D3DXVec3Transform(
    float *out, const float *point, const D3DMATRIX *matrix);
}

namespace AnmDrawLeaf {
int __stdcall BuildWorldSpriteMatrix(AnmVm *vm, AnmManager *manager);
int __stdcall WorldFogSprite(AnmManager *manager, AnmVm *vm);

namespace {
struct WorldFogCamera {
    unsigned char unknown000[0xFC];
    float fogStart, fogEnd;                      // +0x0FC
    unsigned char unknown104[0x114 - 0x104];
    unsigned int fogColor;                       // +0x114
};

struct WorldFogQuadVertex {
    float position[3];
    float u, v;
};

struct WorldFogManager {
    unsigned char unknown000000[0x4E969C];
    WorldFogQuadVertex quad[4];                  // +0x4E969C
};

struct WorldFogCorner {
    float x, y, z, w;
};
}

// 0x00460B80: the world-matrix quad with per-corner distance fog.
int __stdcall WorldFogSprite(AnmManager *manager, AnmVm *vm)
{
    BuildWorldSpriteMatrix(vm, manager);
    const WorldFogCamera *const camera =
        reinterpret_cast<const WorldFogCamera *>(g_AnmSpriteViewport);
    const float range = camera->fogStart - camera->fogEnd;
    const unsigned int color = ((vm->flags >> 16) & 3) != 0 ? vm->secondaryColor : vm->color;

    WorldFogCorner corners[4];
    for (int i = 0; i < 4; ++i) {
        D3DXVec3Transform(&corners[i].x,
            reinterpret_cast<const WorldFogManager *>(manager)->quad[i].position,
            reinterpret_cast<const D3DMATRIX *>(manager->vmWorldMatrix));
        const ZunVec3 delta = {corners[i].x - g_AnmWorldFogEye.x,
            corners[i].y - g_AnmWorldFogEye.y, corners[i].z - g_AnmWorldFogEye.z};
        const float distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (g_AnmProjectedFogStart < distance) {
            const float fade = (g_AnmProjectedFogStart - distance) / range;
            const unsigned char *const channel = reinterpret_cast<const unsigned char *>(&color);
            if (fade >= 1.0f) {
                g_AnmSpriteVertices[i].color =
                    reinterpret_cast<const WorldFogCamera *>(g_AnmSpriteViewport)->fogColor;
                reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color)[3] = channel[3];
            } else {
                reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color)[0] =
                    (unsigned char)(channel[0] -
                    (int)((channel[0] - g_AnmProjectedFogColor.x) * fade));
                reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color)[1] =
                    (unsigned char)(channel[1] -
                    (int)((channel[1] - g_AnmProjectedFogColor.y) * fade));
                reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color)[2] =
                    (unsigned char)(channel[2] -
                    (int)((channel[2] - g_AnmProjectedFogColor.z) * fade));
                reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color)[3] = channel[3];
            }
        } else {
            g_AnmSpriteVertices[i].color = color;
        }
    }

    const int result = SubmitSprite(manager, vm, 2);
    g_AnmSpriteVertices[0].reciprocalW = g_AnmSpriteVertices[1].reciprocalW =
        g_AnmSpriteVertices[2].reciprocalW = g_AnmSpriteVertices[3].reciprocalW = 1.0f;
    return result;
}
}
