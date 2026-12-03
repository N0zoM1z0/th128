#pragma once

#include <d3d9.h>
#include "AnmDraw.hpp"

namespace th128 {
struct AnmDepthWriteState : AnmFogState {
    int depthWrite;

    HRESULT EnableDepthWrite();
    HRESULT DisableDepthWrite();
};

HRESULT __stdcall FlushAndSetRenderState(AnmDepthWriteState *state,
    D3DRENDERSTATETYPE kind, DWORD value);
}
