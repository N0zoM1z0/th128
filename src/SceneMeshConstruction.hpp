#pragma once
#include "EndingMeshHelpers.hpp"
#include "AnmManager.hpp"

namespace th128 {
// Physical views from TH128; original class and TU identities are provisional.
struct SceneMeshVm {
    unsigned char unknown000[0x4AC];
    EndMeshVert *vertices;
    unsigned int flags;
    unsigned char unknown4B4[0x0C];
    int (__fastcall *drawCallback)(SceneMeshVm *);
    unsigned char unknown4C4[8];
    EndMesh *owner;
};
struct SceneScriptMesh {
    int columns, rows;
    AnmId *ids;
    SceneMeshVm **vms;
    EndMeshVert *vertices;
    EndVec3 *positions;
    SceneScriptMesh(int columns, int rows);
    AnmId CreateVm(int rows);
};
typedef char SceneScriptMeshSize[(sizeof(SceneScriptMesh) == 0x18) ? 1 : -1];
typedef char SceneMeshCallbackOffset[(offsetof(SceneMeshVm, drawCallback) == 0x4C0) ? 1 : -1];
typedef char SceneMeshOwnerOffset[(offsetof(SceneMeshVm, owner) == 0x4CC) ? 1 : -1];
}
