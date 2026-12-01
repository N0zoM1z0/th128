#include "../src/SceneMeshConstruction.hpp"
#include <new>

extern "C" void __stdcall SceneMeshConstructionProbe(th128::SceneScriptMesh *mesh,
    int columns, int rows) {
    new (mesh) th128::SceneScriptMesh(columns, rows);
}
