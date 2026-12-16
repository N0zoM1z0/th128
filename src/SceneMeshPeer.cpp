#include "SceneMeshPeer.hpp"
#include "AnmResource.hpp"
#include <stdlib.h>

namespace th128 {
extern AnmResource *g_SceneMeshResource;

static inline AnmVm *ResolveOverlayVm(AnmId &id)
{
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm == 0)
        id.id = 0;
    return vm;
}

AnmId SceneMeshPeerView::CreateOverlayVm(int rows)
{
    AnmId id = g_SceneMeshResource->CreateVmByScript(85, 0, 30, 0);
    AnmVm *vm = ResolveOverlayVm(id);
    vm->extraData = malloc(rows * 2 * sizeof(EndMeshVert));
    vm->flags = (vm->flags & 0xECFFFFFFU) | 0x0C000000U;
    vm->integerVariables[0] = rows;
    if (rows > 2) {
        EndMeshVert *vertex = static_cast<EndMeshVert *>(vm->extraData);
        for (int i = 0; i < rows * 2; ++i) {
            vertex[i].pos.z = 0.0f;
            vertex[i].rhw = 1.0f;
            vertex[i].color = 0xFFFFFFFFU;
        }
    } else {
        vm->flags &= 0xE0FFFFFFU;
    }
    return id;
}
}
