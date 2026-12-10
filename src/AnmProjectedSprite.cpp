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

    // Projection origin and separation are consumed before these lanes
    // become the X and Y corner coordinates.
    struct CornerAxis
    {
        ZunVec3 firstThree;
        float last;
    } x, y;
    x.firstThree.z = x.firstThree.y = x.firstThree.x = 0.0f;
    D3DMATRIX world;
    world._12 = world._13 = world._14 = world._21 = world._23 = world._24 =
        world._31 = world._32 = world._34 = 0.0f;
    world._11 = world._22 = world._33 = world._44 = 1.0f;

    // Both projection calls use this translation (0x0045FE54..0x0045FE98).
    world._41 = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
    world._42 = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
    world._43 = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
    typedef ZunVec3 *(WINAPI *Project)(ZunVec3 *, const ZunVec3 *, const D3DVIEWPORT9 *,
        const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *);
    const Project project = D3DXVec3Project;
    ZunVec3 center;
    const AnmSpriteViewport *camera = g_AnmSpriteViewport;
    project(&center, &x.firstThree, &camera->viewport, &camera->projectionMatrix, &camera->viewMatrix, &world);
    if (center.z < 0.0f || center.z > 1.0f)
        return -1;

    ZunVec3 reference;
    camera = g_AnmSpriteViewport;
    project(&reference, reinterpret_cast<const ZunVec3 *>(camera->unknown000 + 0x30),
        &camera->viewport, &camera->projectionMatrix, &camera->viewMatrix, &world);
    y.firstThree.x = reference.x - center.x;
    y.firstThree.y = reference.y - center.y;
    y.firstThree.z = reference.z - center.z;
    const float distance = sqrtf(y.firstThree.x * y.firstThree.x +
        y.firstThree.y * y.firstThree.y + y.firstThree.z * y.firstThree.z);
    const float scale = (float)(distance * 0.5);
    const float width = vm->uvScrollX * scale * vm->scaleX * vm->scale2X;
    const float height = scale * vm->uvScrollY * vm->scaleY * vm->scale2Y;

    const float centerX = center.x;
    const float centerY = center.y;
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
    const unsigned int flags = vm->flags;
    switch ((flags >> 20) & 3U)
    {
    case 0:
        x.firstThree.x = x.firstThree.z = (float)(-width * 0.5);
        x.firstThree.y = x.last = (float)(width * 0.5);
        break;
    case 1:
        x.firstThree.x = x.firstThree.z = 0.0f;
        x.firstThree.y = x.last = width;
        break;
    case 2:
        x.firstThree.x = x.firstThree.z = -width;
        x.firstThree.y = x.last = 0.0f;
        break;
    }
    switch ((flags >> 22) & 3U)
    {
    case 0:
        y.firstThree.x = y.firstThree.y = (float)(-height * 0.5);
        y.firstThree.z = y.last = (float)(height * 0.5);
        break;
    case 1:
        y.firstThree.x = y.firstThree.y = 0.0f;
        y.firstThree.z = y.last = height;
        break;
    case 2:
        y.firstThree.x = y.firstThree.y = -height;
        y.firstThree.z = y.last = 0.0f;
        break;
    }
    WriteProjectedCorner(g_AnmSpriteVertices[0], centerX, centerY, x.firstThree.x, y.firstThree.x, sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[1], centerX, centerY, x.firstThree.y, y.firstThree.y, sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[2], centerX, centerY, x.firstThree.z, y.firstThree.z, sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[3], centerX, centerY, x.last, y.last, sine, cosine);
    return 0;
}

int __stdcall ProjectedSprite(AnmVm *vm, AnmManager *manager)
{
    if (BuildProjectedSprite(vm) != 0)
        return -1;
    return SubmitSprite(manager, vm, 0);
}
}
