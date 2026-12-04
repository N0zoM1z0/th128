#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"
#include <d3d9.h>

namespace AnmDrawLeaf {
namespace {
struct StripRenderState
{
    unsigned char unknown000[0x4E9688];
    void **textureSlot;
    unsigned char blendMode;
    unsigned char colorMode;
    unsigned char vertexFormatMode;
};
}

int __stdcall TriangleStrip(AnmManager *manager, AnmVm *vm, const void *vertices, int vertexCount)
{
    if (!(vm->flags & 1U)) return -1;
    if (!(vm->flags & 2U)) return -1;
    if (reinterpret_cast<const unsigned char *>(&vm->color)[3] == 0) return -1;

    if (manager->spriteBatchCount != 0)
        manager->FlushSpriteBatch();
    StripRenderState *state = reinterpret_cast<StripRenderState *>(manager);
    void **slot = vm->anmFileEntry->texture;
    if (state->textureSlot != slot)
    {
        state->textureSlot = slot;
        g_Supervisor.d3dDevice->SetTexture(0, static_cast<IDirect3DBaseTexture9 *>(*slot));
    }
    if (state->vertexFormatMode != 3)
    {
        g_Supervisor.d3dDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        state->vertexFormatMode = 3;
    }
    ApplyState(vm, manager);
    if (g_AnmManager->spriteStageMode != 1)
    {
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        g_AnmManager->spriteStageMode = 1;
    }
    g_Supervisor.d3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, vertexCount - 2,
        vertices, sizeof(AnmVmEffect10Vertex));
    return 0;
}
}
