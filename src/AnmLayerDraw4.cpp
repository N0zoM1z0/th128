#include "Supervisor.hpp"
#include "AnmManager.hpp"
#include "AnmViewport.hpp"
#include "AnmDraw.hpp"

namespace {
// Draw-state fields of the supervisor not yet named in its wider layout.
struct Layer4DrawState
{
    unsigned char unknown000[0x43C];
    AnmSpriteViewport layerViewport;    // +0x43C (0x004D329C)
    unsigned char unknown52C[0x558 - 0x52C];
    int drawingWorld;                   // +0x558 (0x004D33B8)
};

__forceinline void DisableFog(AnmFogState &fog)
{
    if (fog.enabled != 0) {
        g_AnmManager->FlushSpriteBatch();
        fog.enabled = 0;
        fog.device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
}
}

// 0x00466710, registered draw callback of layer 4: select the third viewport,
// turn fog off and draw the layer's sprites.
int __fastcall AmcDraw4(void *context)
{
    Layer4DrawState &state = *reinterpret_cast<Layer4DrawState *>(&g_Supervisor);
    g_AnmSpriteViewport = &state.layerViewport;
    g_AnmSpriteViewport->Set2DView();
    g_Supervisor.d3dDevice->SetViewport(&g_AnmSpriteViewport->viewport);
    state.drawingWorld = 2;
    DisableFog(*reinterpret_cast<AnmFogState *>(
        reinterpret_cast<unsigned char *>(&g_Supervisor) + 8));
    return static_cast<AnmManager *>(context)->DrawVmGroup(4);
}
