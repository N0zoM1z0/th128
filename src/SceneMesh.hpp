#pragma once
#include "EndingMeshHelpers.hpp"
namespace th128 {
// Shared physical mesh view; original class identity remains provisional.
struct SceneMesh : EndMesh {
    void SetRectangle(float x, float y, float width, float height);
    void Hide();
};
}
