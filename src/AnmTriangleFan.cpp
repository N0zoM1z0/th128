#include "AnmDraw.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"
#include <d3d9.h>

namespace AnmDrawLeaf {
namespace {
struct FanRenderState
{
    unsigned char unknown000[0x4E9688];
    void **textureSlot;
    unsigned char unknown4E968C[2];
    unsigned char vertexFormatMode;
};
}

int __stdcall TriangleFan(AnmVm *vm, AnmManager *manager, const void *vertices, int vertexCount)
{
    if (manager->spriteBatchCount != 0)
        manager->FlushSpriteBatch();
    FanRenderState *state = reinterpret_cast<FanRenderState *>(manager);
    if (state->vertexFormatMode != 3)
    {
        g_Supervisor.d3dDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        state->vertexFormatMode = 3;
    }
    ApplyState(vm, manager);
    void **slot = vm->anmFileEntry->texture;
    if (state->textureSlot != slot)
    {
        state->textureSlot = slot;
        g_Supervisor.d3dDevice->SetTexture(0, static_cast<IDirect3DBaseTexture9 *>(*slot));
    }
    g_AnmManager->FlushSpriteBatch();
    g_Supervisor.d3dDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    if (state->vertexFormatMode != 1)
    {
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        g_Supervisor.d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        state->vertexFormatMode = 1;
    }
    g_Supervisor.d3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, vertexCount - 2,
        vertices, sizeof(AnmVmEffect10Vertex));
    return 0;
}
}
