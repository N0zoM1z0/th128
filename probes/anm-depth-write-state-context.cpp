#include "AnmDepthWriteState.hpp"
#include "AnmManager.hpp"
#include "Supervisor.hpp"

AnmManager *g_AnmManager;
Supervisor g_Supervisor;

extern "C" void __stdcall AnmDepthWriteStateProbe(th128::AnmDepthWriteState *state,
    D3DRENDERSTATETYPE kind, DWORD value, HRESULT *status, AnmManager *manager)
{
    manager->FlushSpriteBatch();
    status[0] = state->EnableDepthWrite();
    status[1] = state->DisableDepthWrite();
    status[2] = th128::FlushAndSetRenderState(state, kind, value);
}
