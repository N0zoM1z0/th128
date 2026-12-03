#pragma once

#include "SceneMeshConstruction.hpp"

namespace th128 {
struct SceneMeshPeerView : SceneScriptMesh {
    AnmId CreateOverlayVm(int rows);
};
}
