#include "SceneMeshPeer.hpp"
#include "AnmResource.hpp"

extern "C" void __stdcall SceneMeshPeerProbe(th128::SceneMeshPeerView *mesh,
    int rows, AnmId *meshVm, AnmResource *resource, const ZunVec3 *position,
    int scriptIndex, int initialState, unsigned int flags, AnmVm **resolved)
{
    *meshVm = mesh->CreateOverlayVm(rows);
    *resolved = g_AnmManager->GetVmById(resource->CreateVmByScript(scriptIndex, position, initialState, flags));
}
