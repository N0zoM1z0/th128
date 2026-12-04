#include "AnmDraw.hpp"
#include "AnmViewport.hpp"
#include <math.h>

extern "C" __declspec(dllimport) ZunVec3 *WINAPI D3DXVec3Project(
    ZunVec3 *out, const ZunVec3 *in, const D3DVIEWPORT9 *viewport,
    const D3DMATRIX *projection, const D3DMATRIX *view, const D3DMATRIX *world);

namespace AnmDrawLeaf {
namespace {
const ZunVec3 &ProjectionReference(const AnmSpriteViewport &camera)
{
    return *reinterpret_cast<const ZunVec3 *>(camera.unknown000 + 0x30);
}

inline void WriteProjectedCorner(AnmVmEffect10Vertex &vertex, const ZunVec3 &center,
    float u, float v, float sine, float cosine)
{
    vertex.x = (cosine * u - sine * v) + center.x;
    vertex.y = (cosine * v + sine * u) + center.y;
}
}

// Natural projection path; the original uses hand-written x87 trig, so this
// builder is not exact. Its caller has an independent linked comparison.
int __fastcall BuildProjectedSprite(AnmVm *vm)
{
    const float angle = vm->unknown02C;
    D3DMATRIX world = {};
    world._11 = world._22 = world._33 = world._44 = 1.0f;

    const ZunVec3 origin = {
        vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x,
        vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y,
        vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z
    };
    typedef ZunVec3 *(WINAPI *Project)(ZunVec3 *, const ZunVec3 *, const D3DVIEWPORT9 *,
        const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *);
    const Project project = D3DXVec3Project;
    ZunVec3 center;
    const AnmSpriteViewport *camera = g_AnmSpriteViewport;
    project(&center, &origin, &camera->viewport, &camera->projectionMatrix, &camera->viewMatrix, &world);
    if (center.z < 0.0f || center.z > 1.0f)
        return -1;

    ZunVec3 reference;
    camera = g_AnmSpriteViewport;
    project(&reference, &ProjectionReference(*camera), &camera->viewport,
        &camera->projectionMatrix, &camera->viewMatrix, &world);
    const ZunVec3 delta = { reference.x - center.x, reference.y - center.y, reference.z - center.z };
    const float distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    const float scale = (float)(distance * 0.5);
    const float width = vm->uvScrollX * scale * vm->scaleX * vm->scale2X;
    const float height = scale * vm->uvScrollY * vm->scaleY * vm->scale2Y;

    g_AnmSpriteVertices[0].z = g_AnmSpriteVertices[1].z =
        g_AnmSpriteVertices[2].z = g_AnmSpriteVertices[3].z = center.z;
    const float cosine = (float)cos((double)angle);
    const float sine = (float)sin((double)angle);
    float x[4], y[4];
    const unsigned int flags = vm->flags;
    switch ((flags >> 20) & 3U)
    {
    case 0:
        x[0] = x[2] = (float)(-width * 0.5);
        x[1] = x[3] = (float)(width * 0.5);
        break;
    case 1:
        x[0] = x[2] = 0.0f;
        x[1] = x[3] = width;
        break;
    case 2:
        x[0] = x[2] = -width;
        x[1] = x[3] = 0.0f;
        break;
    }
    switch ((flags >> 22) & 3U)
    {
    case 0:
        y[0] = y[1] = (float)(-height * 0.5);
        y[2] = y[3] = (float)(height * 0.5);
        break;
    case 1:
        y[0] = y[1] = 0.0f;
        y[2] = y[3] = height;
        break;
    case 2:
        y[0] = y[1] = -height;
        y[2] = y[3] = 0.0f;
        break;
    }
    WriteProjectedCorner(g_AnmSpriteVertices[0], center, x[0], y[0], sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[1], center, x[1], y[1], sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[2], center, x[2], y[2], sine, cosine);
    WriteProjectedCorner(g_AnmSpriteVertices[3], center, x[3], y[3], sine, cosine);
    return 0;
}

int __stdcall ProjectedSprite(AnmVm *vm, AnmManager *manager)
{
    if (BuildProjectedSprite(vm) != 0)
        return -1;
    return SubmitSprite(manager, vm, 0);
}
}
