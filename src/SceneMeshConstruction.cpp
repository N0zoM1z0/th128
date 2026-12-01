#include "SceneMeshConstruction.hpp"
#include "AnmResource.hpp"
#include <stdlib.h>

namespace th128 {
extern void *g_LfcSurfaceA;
extern AnmResource *g_SceneMeshResource;

int __fastcall SceneMeshDrawCallback(SceneMeshVm *vm) {
    vm->owner->CopyToVms();
    return 0;
}

AnmId SceneScriptMesh::CreateVm(int rows) {
    AnmId id = g_SceneMeshResource->CreateVm(NULL, 82, 29, 0);
    AnmVm *vm = g_AnmManager->GetVmById(id);
    if (vm == NULL)
        id.id = 0;
    vm->extraData = malloc(rows * 2 * sizeof(EndMeshVert));
    if (rows > 2) {
        vm->flags = (vm->flags & 0xECFFFFFFu) | 0x0C000000u;
        vm->integerVariables[0] = rows;
        EndMeshVert *vertex = static_cast<EndMeshVert *>(vm->extraData);
        for (int i = 0; i < rows * 2; ++i) {
            vertex[i].pos.z = 0.0f;
            vertex[i].rhw = 1.0f;
            vertex[i].color = 0xFFFFFFFFu;
        }
    } else {
        vm->flags &= 0xE0FFFFFFu;
    }
    return id;
}

SceneScriptMesh::SceneScriptMesh(int columnCount, int rowCount) {
    if (g_LfcSurfaceA == NULL) {
        columns = rows = 0;
        ids = NULL;
        vms = NULL;
        vertices = NULL;
        positions = NULL;
        return;
    }
    columns = columnCount;
    rows = rowCount;
    ids = static_cast<AnmId *>(malloc(columnCount * sizeof(AnmId) - 1));
    vms = static_cast<SceneMeshVm **>(malloc(columnCount * sizeof(SceneMeshVm *) - 1));
    vertices = static_cast<EndMeshVert *>(malloc(columnCount * rowCount * sizeof(EndMeshVert)));
    positions = static_cast<EndVec3 *>(malloc(columnCount * rowCount * sizeof(EndVec3)));
    for (int i = 0; i < columns - 1; ++i) {
        ids[i] = CreateVm(rowCount);
        AnmVm *vm = g_AnmManager->GetVmById(ids[i]);
        if (vm == NULL)
            ids[i].id = 0;
        vms[i] = reinterpret_cast<SceneMeshVm *>(vm);
        vms[i]->drawCallback = SceneMeshDrawCallback;
        vms[i]->owner = reinterpret_cast<EndMesh *>(this);
        vms[i]->flags &= ~0xE0u;
    }
}
}
