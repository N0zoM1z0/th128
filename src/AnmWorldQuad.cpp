#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include <d3d9.h>

extern "C" {
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *out, float angle);
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *out, float angle);
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *out, float angle);
__declspec(dllimport) D3DMATRIX *WINAPI D3DXMatrixMultiply(
    D3DMATRIX *out, const D3DMATRIX *left, const D3DMATRIX *right);
}

namespace AnmDrawLeaf {
namespace {
inline void CopyWithXScale(D3DMATRIX &out, const D3DMATRIX &in, double scale)
{
    out = in;
    out._11 = (float)(scale * out._11);
}
}

// Prepare the shared matrix for the ordinary and fogged world-sprite paths.
int __stdcall BuildWorldSpriteMatrix(AnmVm *vm, AnmManager *manager)
{
    D3DMATRIX matrix;
    const unsigned int flags = vm->flags;
    if (!(flags & 0x8000U) && (flags & 0xCU))
    {
        CopyWithXScale((*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), *reinterpret_cast<const D3DMATRIX *>(vm->transformMatrix),
            (double)vm->scale2X * vm->scaleX);
        (*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix))._22 = vm->scale2Y * vm->scaleY * (*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix))._22;
        vm->flags = flags & ~8U;

        typedef D3DMATRIX *(WINAPI *Multiply)(D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *);
        const Multiply multiply = D3DXMatrixMultiply;
        if (vm->unknown024 != 0.0f)
        {
            D3DXMatrixRotationX(&matrix, vm->unknown024);
            multiply(&(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &matrix);
        }
        if (vm->unknown028 != 0.0f)
        {
            D3DXMatrixRotationY(&matrix, vm->unknown028);
            multiply(&(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &matrix);
        }
        if (vm->unknown02C != 0.0f)
        {
            D3DXMatrixRotationZ(&matrix, vm->unknown02C);
            multiply(&(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)), &matrix);
        }
        vm->flags &= ~4U;
    }

    matrix = (*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix));
    matrix._41 = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x + matrix._41;
    matrix._42 = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y + matrix._42;
    matrix._43 = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
    *reinterpret_cast<D3DMATRIX *>(manager->vmWorldMatrix) = matrix;
    return 0;
}

int __stdcall WorldMatrixBatchSprite(AnmVm *vm, AnmManager *manager)
{
    BuildWorldSpriteMatrix(vm, manager);
    const int result = SubmitSprite(manager, vm, 0);
    g_AnmSpriteVertices[0].reciprocalW = g_AnmSpriteVertices[1].reciprocalW =
        g_AnmSpriteVertices[2].reciprocalW = g_AnmSpriteVertices[3].reciprocalW = 1.0f;
    return result;
}
}
