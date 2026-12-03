#include "AnmDepthWriteState.hpp"
#include "AnmManager.hpp"

namespace th128 {
HRESULT AnmDepthWriteState::EnableDepthWrite()
{
    if (depthWrite != TRUE) {
        g_AnmManager->FlushSpriteBatch();
        depthWrite = TRUE;
        return device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    return D3D_OK;
}

HRESULT AnmDepthWriteState::DisableDepthWrite()
{
    if (depthWrite != FALSE) {
        g_AnmManager->FlushSpriteBatch();
        depthWrite = FALSE;
        return device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return D3D_OK;
}

HRESULT __stdcall FlushAndSetRenderState(AnmDepthWriteState *state,
    D3DRENDERSTATETYPE kind, DWORD value)
{
    g_AnmManager->FlushSpriteBatch();
    return state->device->SetRenderState(kind, value);
}
}
