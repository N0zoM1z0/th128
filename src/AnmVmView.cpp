#include "AnmVm.hpp"
#include "AnmVmView.hpp"
#include <math.h>

namespace
{
struct ViewVector : ZunVec3
{
    ViewVector(float vx, float vy, float vz)
    {
        x = vx;
        y = vy;
        z = vz;
    }
};
// Return each sum as a vector value before the next translation stage.
inline ViewVector AddViewVectors(const ZunVec3 &a, const ZunVec3 &b)
{
    return ViewVector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline ViewVector GetViewParentTranslation(const AnmVm *parent)
{
    return AddViewVectors(
        AddViewVectors(parent->secondaryPosition, parent->position),
        parent->alternatePosition);
}

inline void TranslateViewCorner(ZunVec3 &corner, const ZunVec3 &offset)
{
    corner.x = (offset.x + corner.x);
    corner.y = offset.y + corner.y;
    corner.z = offset.z + corner.z;
}
}

void __stdcall BuildAnmVmViewCornersMode0(
    const AnmVm *vm,
    float *topLeft,
    float *topRight,
    float *bottomLeft,
    float *bottomRight)
{
    ZunVec3 *tl = reinterpret_cast<ZunVec3 *>(topLeft);
    ZunVec3 *tr = reinterpret_cast<ZunVec3 *>(topRight);
    ZunVec3 *bl = reinterpret_cast<ZunVec3 *>(bottomLeft);
    ZunVec3 *br = reinterpret_cast<ZunVec3 *>(bottomRight);
    float w = (vm->uvScrollX * vm->scaleX) * vm->scale2X;
    float h = vm->uvScrollY * vm->scaleY * vm->scale2Y;
    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        w *= vm->parentVm->scale2X * vm->parentVm->scaleX;
        h *= vm->parentVm->scale2Y * vm->parentVm->scaleY;
    }

    float halfH = (float)(h * 0.5);
    // Anchor 3 preserves the caller's existing coordinates.
    switch ((vm->flags >> 20) & 3U)
    {
    case 0:
    {
        float left = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) - (float)(w * 0.5);
        left = (float)floor((double)left);
        tl->x = bl->x = left;
        tr->x = br->x = left + w;
        break;
    }
    case 1:
    {
        tl->x = bl->x = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
        tr->x = br->x = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) + w;
        break;
    }
    case 2:
    {
        tl->x = bl->x = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) - w;
        tr->x = br->x = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
        break;
    }
    }

    switch ((vm->flags >> 22) & 3U)
    {
    case 0:
    {
        float top = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) - halfH;
        tl->y = tr->y = (float)floor((double)top);
        bl->y = br->y = tl->y + h;
        break;
    }
    case 1:
    {
        tl->y = tr->y = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
        bl->y = br->y = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) + h;
        break;
    }
    case 2:
    {
        tl->y = tr->y = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) - h;
        bl->y = br->y = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
        break;
    }
    }

    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        TranslateViewCorner(*tl, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*tr, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*bl, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*br, GetViewParentTranslation(vm->parentVm));
    }

    tl->z = tr->z = bl->z = br->z = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
}

void __stdcall BuildAnmVmViewCornersMode23(
    const AnmVm *vm,
    float *topLeft,
    float *topRight,
    float *bottomLeft,
    float *bottomRight)
{
    ZunVec3 *tl = reinterpret_cast<ZunVec3 *>(topLeft);
    ZunVec3 *tr = reinterpret_cast<ZunVec3 *>(topRight);
    ZunVec3 *bl = reinterpret_cast<ZunVec3 *>(bottomLeft);
    ZunVec3 *br = reinterpret_cast<ZunVec3 *>(bottomRight);
    float w = vm->uvScrollX * vm->scaleX * vm->scale2X;
    float h = vm->uvScrollY * vm->scaleY * vm->scale2Y;
    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        w *= vm->parentVm->scale2X * vm->parentVm->scaleX;
        h *= vm->parentVm->scale2Y * vm->parentVm->scaleY;
    }

    float halfH = (float)(h * 0.5);
    // Anchor 3 preserves the caller's existing coordinates.
    switch ((vm->flags >> 20) & 3U)
    {
    case 0:
    {
        tl->x = bl->x = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) - (float)(w * 0.5);
        tr->x = br->x = tl->x + w;
        break;
    }
    case 1:
    {
        tl->x = bl->x = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
        tr->x = br->x = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) + w;
        break;
    }
    case 2:
    {
        tl->x = bl->x = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) - w;
        tr->x = br->x = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
        break;
    }
    }

    switch ((vm->flags >> 22) & 3U)
    {
    case 0:
    {
        tl->y = tr->y = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) - halfH;
        bl->y = br->y = tl->y + h;
        break;
    }
    case 1:
    {
        tl->y = tr->y = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
        bl->y = br->y = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) + h;
        break;
    }
    case 2:
    {
        tl->y = tr->y = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) - h;
        bl->y = br->y = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
        break;
    }
    }

    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        TranslateViewCorner(*tl, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*tr, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*bl, GetViewParentTranslation(vm->parentVm));
        TranslateViewCorner(*br, GetViewParentTranslation(vm->parentVm));
    }

    tl->z = tr->z = bl->z = br->z = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
}

// The original computes the rotation's cosine and sine with its own x87
// inline assembly (FSINCOS at 0x0045FAFC); VC10 cannot emit FSINCOS from C++.
// Only that instruction sequence is assembly; everything else is C++.
void __stdcall BuildAnmVmViewCornersMode1(
    const AnmVm *vm,
    float *topLeft,
    float *topRight,
    float *bottomLeft,
    float *bottomRight)
{
    float angle = vm->unknown02C;
    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        angle = vm->parentVm->unknown02C + angle;
    }

    float cosine;
    float sine;
    __asm
    {
        fld angle
        fsincos
        fstp cosine
        fstp sine
    }

    float x = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
    float y = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
    float width = vm->uvScrollX * vm->scaleX * vm->scale2X;
    float height = vm->uvScrollY * vm->scaleY * vm->scale2Y;
    if (vm->parentVm != 0 && (vm->stateFlags & 0x100U) == 0)
    {
        x = vm->parentVm->position.x + vm->parentVm->secondaryPosition.x + vm->parentVm->alternatePosition.x + x;
        y = vm->parentVm->position.y + vm->parentVm->secondaryPosition.y + vm->parentVm->alternatePosition.y + y;
        width = vm->parentVm->scale2X * vm->parentVm->scaleX * width;
        height = vm->parentVm->scale2Y * vm->parentVm->scaleY * height;
    }

    float cornerX[4];
    float cornerY[4];
    switch ((vm->flags >> 20) & 3U)
    {
    case 0:
        cornerX[0] = cornerX[2] = -width * 0.5;
        cornerX[1] = cornerX[3] = width * 0.5;
        break;
    case 1:
        cornerX[0] = cornerX[2] = 0.0f;
        cornerX[1] = cornerX[3] = width;
        break;
    case 2:
        cornerX[0] = cornerX[2] = -width;
        cornerX[1] = cornerX[3] = 0.0f;
        break;
    }
    switch ((vm->flags >> 22) & 3U)
    {
    case 0:
        cornerY[0] = cornerY[1] = -height * 0.5;
        cornerY[2] = cornerY[3] = height * 0.5;
        break;
    case 1:
        cornerY[0] = cornerY[1] = 0.0f;
        cornerY[2] = cornerY[3] = height;
        break;
    case 2:
        cornerY[0] = cornerY[1] = -height;
        cornerY[2] = cornerY[3] = 0.0f;
        break;
    }

    topLeft[0] = cornerX[0] * cosine - cornerY[0] * sine + x;
    topLeft[1] = cornerX[0] * sine + cornerY[0] * cosine + y;
    topRight[0] = cornerX[1] * cosine - cornerY[1] * sine + x;
    topRight[1] = cornerX[1] * sine + cornerY[1] * cosine + y;
    bottomLeft[0] = cornerX[2] * cosine - cornerY[2] * sine + x;
    bottomLeft[1] = cornerX[2] * sine + cornerY[2] * cosine + y;
    bottomRight[0] = cornerX[3] * cosine - cornerY[3] * sine + x;
    bottomRight[1] = cornerX[3] * sine + cornerY[3] * cosine + y;

    topLeft[2] = topRight[2] = bottomLeft[2] = bottomRight[2] =
        vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
}

void BuildAnmVmViewCorners(const AnmVm *vm, float *corners)
{
    // Each builder receives the four corners through its own LTCG call setup.
    switch ((vm->flags >> 24) & 0x1FU)
    {
    case 0:
        BuildAnmVmViewCornersMode0(vm, corners, corners + 3, corners + 6, corners + 9);
        break;
    case 1:
        BuildAnmVmViewCornersMode1(vm, corners, corners + 3, corners + 6, corners + 9);
        break;
    case 2:
    case 3:
        BuildAnmVmViewCornersMode23(vm, corners, corners + 3, corners + 6, corners + 9);
        break;
    }
}
