#include "AnmDraw.hpp"
#include "AnmViewport.hpp"
#include <math.h>

extern "C" __declspec(dllimport) ZunVec3 *WINAPI D3DXVec3Project(
    ZunVec3 *out, const ZunVec3 *in, const D3DVIEWPORT9 *viewport,
    const D3DMATRIX *projection, const D3DMATRIX *view, const D3DMATRIX *world);

namespace AnmDrawLeaf {
namespace {
inline void WriteProjectedCorner(AnmVmEffect10Vertex &vertex, float centerX, float centerY,
    float u, float v, float sine, float cosine)
{
    vertex.x = (cosine * u - sine * v) + centerX;
    vertex.y = (cosine * v + sine * u) + centerY;
}
}

int __fastcall BuildProjectedSprite(AnmVm *vm)
{
    const float angle = vm->unknown02C;
    float cosine, sine;
    // JP v1.00a 0x0045FDC5..0x0045FDD2: original pre-projection x87 trig.
    __asm
    {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }

    ZunVec3 origin = {0.0f, 0.0f, 0.0f};
    D3DMATRIX world;
    world._12 = world._13 = world._14 = world._21 = world._23 = world._24 =
        world._31 = world._32 = world._34 = 0.0f;
    world._11 = world._22 = world._33 = world._44 = 1.0f;

    // Both projection calls use this translation (0x0045FE54..0x0045FE98).
    world._41 = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
    world._42 = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
    world._43 = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
    ZunVec3 center;
    D3DXVec3Project(&center, &origin, &g_AnmSpriteViewport->viewport, &g_AnmSpriteViewport->projectionMatrix, &g_AnmSpriteViewport->viewMatrix, &world);
    if (center.z < 0.0f || center.z > 1.0f)
        return -1;

    ZunVec3 reference;
    D3DXVec3Project(&reference, reinterpret_cast<const ZunVec3 *>(g_AnmSpriteViewport->unknown000 + 0x30),
        &g_AnmSpriteViewport->viewport, &g_AnmSpriteViewport->projectionMatrix, &g_AnmSpriteViewport->viewMatrix, &world);
    const ZunVec3 difference = {reference.x - center.x,
        reference.y - center.y, reference.z - center.z};
    float x = (float)(sqrtf(difference.x * difference.x +
        difference.y * difference.y + difference.z * difference.z) * 0.5);
    const float width = vm->uvScrollX * x * vm->scaleX * vm->scale2X;
    const float height = x * vm->uvScrollY * vm->scaleY * vm->scale2Y;

    x = center.x;
    const float y = center.y;
    g_AnmSpriteVertices[0].z = g_AnmSpriteVertices[1].z =
        g_AnmSpriteVertices[2].z = g_AnmSpriteVertices[3].z = center.z;
    // JP v1.00a 0x0045FFB1..0x0045FFBE: original inline x87 trig.
    __asm
    {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }
    float localX[4], localY[4];
    const unsigned int flags = vm->flags;
    switch ((flags >> 20) & 3U)
    {
    case 0:
        localX[0] = localX[2] = (float)(-width * 0.5);
        localX[1] = localX[3] = (float)(width * 0.5);
        break;
    case 1:
        localX[0] = localX[2] = 0.0f;
        localX[1] = localX[3] = width;
        break;
    case 2:
        localX[0] = localX[2] = -width;
        localX[1] = localX[3] = 0.0f;
        break;
    }
    switch ((flags >> 22) & 3U)
    {
    case 0:
        localY[0] = localY[1] = (float)(-height * 0.5);
        localY[2] = localY[3] = (float)(height * 0.5);
        break;
    case 1:
        localY[0] = localY[1] = 0.0f;
        localY[2] = localY[3] = height;
        break;
    case 2:
        localY[0] = localY[1] = -height;
        localY[2] = localY[3] = 0.0f;
        break;
    }
    for (int i = 0; i < 4; ++i)
    {
        g_AnmSpriteVertices[i].x = x + (cosine * localX[i] - sine * localY[i]);
        g_AnmSpriteVertices[i].y = y + (cosine * localY[i] + sine * localX[i]);
    }
    return 0;
}

int __stdcall ProjectedSprite(AnmVm *vm, AnmManager *manager)
{
    if (BuildProjectedSprite(vm) != 0)
        return -1;
    return SubmitSprite(manager, vm, 0);
}
}
