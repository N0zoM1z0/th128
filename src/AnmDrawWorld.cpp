#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"

#include <d3d9.h>
#include <math.h>

// The D3DX imports used here (d3dx9 headers are not part of the toolchain).
extern "C"
{
    __declspec(dllimport) D3DMATRIX *__stdcall D3DXMatrixMultiply(
        D3DMATRIX *out, const D3DMATRIX *first, const D3DMATRIX *second);
    __declspec(dllimport) D3DMATRIX *__stdcall D3DXMatrixRotationX(D3DMATRIX *out, float angle);
    __declspec(dllimport) D3DMATRIX *__stdcall D3DXMatrixRotationY(D3DMATRIX *out, float angle);
    __declspec(dllimport) D3DMATRIX *__stdcall D3DXMatrixRotationZ(D3DMATRIX *out, float angle);
}

namespace AnmDrawLeaf
{
    int __stdcall WorldMatrixSprite(AnmVm *, AnmManager *);        // 0x00460DD0
}

namespace
{
    // Partial view of the manager's render-state cache.
    struct AnmWorldState
    {
        unsigned char unknown000000[0x4E9684];
        unsigned int textureFactor;                 // +0x4E9684
        void **textureSlot;                         // +0x4E9688
        unsigned char unknown4E968C[2];
        unsigned char vertexFormatMode;             // +0x4E968E
        unsigned char unknown4E968F[0x4E9694 - 0x4E968F];
        AnmFileEntry *textureTransformEntry;        // +0x4E9694
        IDirect3DVertexBuffer9 *quadBuffer;         // +0x4E9698
    };

    union AnmWorldColor
    {
        unsigned int value;
        unsigned char channels[4];
    };

    inline void CopyWithXScale(D3DMATRIX &out, const D3DMATRIX &in, double scale)
    {
        out = in;
        out._11 = (float)(scale * out._11);
    }

    inline unsigned char ModulateChannel(unsigned char channel, unsigned char factor)
    {
        unsigned int scaled = ((unsigned int)channel * factor) >> 7;
        if (scaled >= 256)
            scaled = 255;
        return (unsigned char)scaled;
    }
}

// 0x00460DD0: draw the VM's unit quad through its world matrix.
int __stdcall AnmDrawLeaf::WorldMatrixSprite(AnmVm *vm, AnmManager *manager)
{
    if ((vm->flags & 1) == 0)
        return -1;
    if ((vm->flags & 2) == 0)
        return -1;
    if (((const unsigned char *)&vm->color)[3] == 0)
        return -1;
    D3DMATRIX world;
    D3DMATRIX rotation;
    D3DMATRIX texture;
    if (manager->spriteBatchCount != 0)
        manager->FlushSpriteBatch();

    const unsigned int flags = vm->flags;
    if ((flags & 0x8000) == 0 && (flags & 0xC) != 0)
    {
        CopyWithXScale(*reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix),
            *reinterpret_cast<const D3DMATRIX *>(vm->transformMatrix),
            (double)vm->scale2X * vm->scaleX);
        reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)->_22 =
            vm->scale2Y * vm->scaleY * reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix)->_22;
        vm->flags = flags & ~8U;
        if (vm->unknown024 != 0.0f)
        {
            D3DXMatrixRotationX(&rotation, vm->unknown024);
            D3DXMatrixMultiply(reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix),
                reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix), &rotation);
        }
        if (vm->unknown028 != 0.0f)
        {
            D3DXMatrixRotationY(&rotation, vm->unknown028);
            D3DXMatrixMultiply(reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix),
                reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix), &rotation);
        }
        if (vm->unknown02C != 0.0f)
        {
            D3DXMatrixRotationZ(&rotation, vm->unknown02C);
            D3DXMatrixMultiply(reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix),
                reinterpret_cast<D3DMATRIX *>(vm->textureTransformMatrix), &rotation);
        }
        vm->flags &= ~4U;
    }

    world = reinterpret_cast<D3DMATRIX &>(vm->textureTransformMatrix);
    switch ((vm->flags >> 20) & 3)
    {
    case 0:
        world._41 = vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x;
        break;
    case 1:
        world._41 = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) -
            fabsf((float)(vm->uvScrollX * vm->scaleX * vm->scale2X * 0.5));
        break;
    case 2:
        world._41 = (vm->position.x + vm->secondaryPosition.x + vm->alternatePosition.x) +
            fabsf((float)(vm->uvScrollX * vm->scaleX * vm->scale2X * 0.5));
        break;
    }
    switch ((vm->flags >> 22) & 3)
    {
    case 0:
        world._42 = vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y;
        break;
    case 1:
        world._42 = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) -
            fabsf((float)(vm->uvScrollY * vm->scaleY * vm->scale2Y * 0.5));
        break;
    case 2:
        world._42 = (vm->position.y + vm->secondaryPosition.y + vm->alternatePosition.y) +
            fabsf((float)(vm->uvScrollY * vm->scaleY * vm->scale2Y * 0.5));
        break;
    }
    world._43 = vm->position.z + vm->secondaryPosition.z;

    AnmDrawLeaf::ApplyState(manager, vm);
    AnmWorldState *const state = reinterpret_cast<AnmWorldState *>(manager);
    AnmWorldColor color;
    color.value = ((vm->flags >> 16) & 3) != 0 ? vm->secondaryColor : vm->color;
    if (manager->colorModulationEnabled != 0)
    {
        color.channels[2] = ModulateChannel(color.channels[2], manager->colorModulation[2]);
        color.channels[1] = ModulateChannel(color.channels[1], manager->colorModulation[1]);
        color.channels[0] = ModulateChannel(color.channels[0], manager->colorModulation[0]);
        color.channels[3] = ModulateChannel(color.channels[3], manager->colorModulation[3]);
    }
    if (state->textureFactor != color.value)
    {
        manager->FlushSpriteBatch();
        state->textureFactor = color.value;
        g_Supervisor.d3dDevice->SetRenderState(D3DRS_TEXTUREFACTOR, color.value);
    }

    world._43 = vm->position.z + vm->secondaryPosition.z + vm->alternatePosition.z;
    g_Supervisor.d3dDevice->SetTransform(D3DTS_WORLD, &world);

    void **const slot = vm->anmFileEntry->texture;
    if (state->textureSlot != slot)
    {
        state->textureSlot = slot;
        g_Supervisor.d3dDevice->SetTexture(0, *reinterpret_cast<IDirect3DBaseTexture9 **>(slot));
    }
    // The original tests the X scroll twice and never the Y scroll.
    if (state->textureTransformEntry != vm->anmFileEntry || vm->textureScrollX != 0.0f ||
        vm->textureScrollX != 0.0f || vm->unknown058 != 1.0f || vm->unknown05C != 1.0f)
    {
        state->textureTransformEntry = vm->anmFileEntry;
        texture = reinterpret_cast<D3DMATRIX &>(vm->spriteScaleMatrix);
        texture._31 = vm->textureRect[0][0] + vm->textureScrollX;
        texture._32 = vm->textureRect[0][1] + vm->textureScrollY;
        texture._11 *= vm->unknown058;
        texture._22 *= vm->unknown05C;
        g_Supervisor.d3dDevice->SetTransform(D3DTS_TEXTURE0, &texture);
    }
    if (state->vertexFormatMode != 2)
    {
        g_Supervisor.d3dDevice->SetStreamSource(0, state->quadBuffer, 0, 0x14);
        g_Supervisor.d3dDevice->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        state->vertexFormatMode = 2;
    }
    if (g_AnmManager->spriteStageMode != 1)
    {
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        g_AnmManager->spriteStageMode = 1;
    }
    g_Supervisor.d3dDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
    return 0;
}
