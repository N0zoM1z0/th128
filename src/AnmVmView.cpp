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
        top = (float)floor((double)top);
        tl->y = tr->y = top;
        bl->y = br->y = top + h;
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
        *tl += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *tr += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *bl += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *br += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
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
        *tl += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *tr += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *bl += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
        *br += AddViewVectors(
            AddViewVectors(vm->parentVm->secondaryPosition, vm->parentVm->position),
            vm->parentVm->alternatePosition);
    }

    tl->z = tr->z = bl->z = br->z = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
}

void BuildAnmVmViewCornersMode1(
    const AnmVm *vm,
    float *topLeft,
    float *topRight,
    float *bottomLeft,
    float *bottomRight)
{
    const AnmVm *parent = vm->parentVm;
    const bool inheritParent = parent != 0 && (vm->stateFlags & 0x100U) == 0;

    float angle = vm->unknown02C;
    if (inheritParent)
    {
        angle += parent->unknown02C;
    }
    const float cosine = (float)cos((double)angle);
    const float sine = (float)sin((double)angle);

    float width = vm->uvScrollX * vm->scaleX * vm->scale2X;
    float height = vm->uvScrollY * vm->scaleY * vm->scale2Y;
    if (inheritParent)
    {
        width = parent->scale2X * parent->scaleX * width;
        height = parent->scale2Y * parent->scaleY * height;
    }

    float originX =
        vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
    float originY =
        vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
    if (inheritParent)
    {
        originX += parent->position.x +
            parent->secondaryPosition.x + parent->alternatePosition.x;
        originY += parent->position.y +
            parent->secondaryPosition.y + parent->alternatePosition.y;
    }

    const float centerZ =
        vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;

    float left = 0.0f;
    float right = 0.0f;
    switch ((vm->flags >> 20) & 3U)
    {
    case 0:
        left = -width * 0.5f;
        right = width * 0.5f;
        break;
    case 1:
        right = width;
        break;
    case 2:
        left = -width;
        break;
    }

    float top = 0.0f;
    float bottom = 0.0f;
    switch ((vm->flags >> 22) & 3U)
    {
    case 0:
        top = -height * 0.5f;
        bottom = height * 0.5f;
        break;
    case 1:
        bottom = height;
        break;
    case 2:
        top = -height;
        break;
    }

    topLeft[0] = originX + cosine * left - sine * top;
    topLeft[1] = originY + cosine * top + sine * left;
    topRight[0] = originX + cosine * right - sine * top;
    topRight[1] = originY + cosine * top + sine * right;
    bottomLeft[0] = originX + cosine * left - sine * bottom;
    bottomLeft[1] = originY + cosine * bottom + sine * left;
    bottomRight[0] = originX + cosine * right - sine * bottom;
    bottomRight[1] = originY + cosine * bottom + sine * right;

    topLeft[2] = centerZ;
    topRight[2] = centerZ;
    bottomLeft[2] = centerZ;
    bottomRight[2] = centerZ;
}

void BuildAnmVmViewCorners(const AnmVm *vm, float *corners)
{
    float *topLeft = corners;
    float *topRight = corners + 3;
    float *bottomLeft = corners + 6;
    float *bottomRight = corners + 9;

    switch ((vm->flags >> 24) & 0x1FU)
    {
    case 0:
        BuildAnmVmViewCornersMode0(vm, topLeft, topRight, bottomLeft, bottomRight);
        break;
    case 1:
        BuildAnmVmViewCornersMode1(vm, topLeft, topRight, bottomLeft, bottomRight);
        break;
    case 2:
    case 3:
        BuildAnmVmViewCornersMode23(vm, topLeft, topRight, bottomLeft, bottomRight);
        break;
    }
}
