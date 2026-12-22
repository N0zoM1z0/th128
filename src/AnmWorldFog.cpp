#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include <math.h>

extern float g_AnmProjectedFogStart;   // 0x004D3168
extern ZunVec3 g_AnmProjectedFogColor; // 0x004D3170, B/G/R as floats
extern ZunVec3 g_AnmWorldFogEye;       // 0x004D306C

extern "C" {
__declspec(dllimport) float *__stdcall D3DXVec3TransformCoord(
    float *out, const float *point, const D3DMATRIX *matrix);
}

namespace AnmDrawLeaf {
int __stdcall BuildWorldSpriteMatrix(AnmVm *vm, AnmManager *manager);
int __stdcall WorldFogSprite(AnmVm *vm, AnmManager *manager);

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
int __stdcall WorldFogSprite(AnmVm *vm, AnmManager *manager)
{
    BuildWorldSpriteMatrix(vm, manager);
    const WorldFogCamera *const camera =
        reinterpret_cast<const WorldFogCamera *>(g_AnmSpriteViewport);
    const float range = camera->fogStart - camera->fogEnd;
    const unsigned int color = ((vm->flags >> 16) & 3) != 0 ? vm->secondaryColor : vm->color;

    const WorldFogQuadVertex *const quad =
        reinterpret_cast<const WorldFogManager *>(manager)->quad;
    const D3DMATRIX *const matrix = reinterpret_cast<const D3DMATRIX *>(manager->vmWorldMatrix);
    WorldFogCorner corners[4];
    for (int i = 0; i < 4; ++i) {
        D3DXVec3TransformCoord(&corners[i].x, quad[i].position, matrix);
        const float x = corners[i].x - g_AnmWorldFogEye.x;
        const float y = corners[i].y - g_AnmWorldFogEye.y;
        const float z = corners[i].z - g_AnmWorldFogEye.z;
        const float distance = sqrtf(x * x + y * y + z * z);
        unsigned char *const out =
            reinterpret_cast<unsigned char *>(&g_AnmSpriteVertices[i].color);
        if (!(distance <= g_AnmProjectedFogStart)) {
            const float fade = (g_AnmProjectedFogStart - distance) / range;
            const unsigned char *const channel = reinterpret_cast<const unsigned char *>(&color);
            if (!(fade < 1.0f)) {
                g_AnmSpriteVertices[i].color =
                    reinterpret_cast<const WorldFogCamera *>(g_AnmSpriteViewport)->fogColor;
                out[3] = channel[3];
            } else {
                out[0] = (unsigned char)(channel[0] -
                    (int)((channel[0] - g_AnmProjectedFogColor.x) * fade));
                out[1] = (unsigned char)(channel[1] -
                    (int)((channel[1] - g_AnmProjectedFogColor.y) * fade));
                out[2] = (unsigned char)(channel[2] -
                    (int)((channel[2] - g_AnmProjectedFogColor.z) * fade));
                out[3] = channel[3];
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
