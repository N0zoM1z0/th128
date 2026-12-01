#pragma once

#include "SceneFlash.hpp"
#include <d3d9.h>

namespace th128 {
// Physical camera view; original class and translation unit are unproved.
struct SceneVector { float x, y, z; };

struct SceneRenderCamera {
    SceneVector pos, at, up, direction, right, offset;
    float fieldOfView;
    D3DMATRIX viewMatrix, projectionMatrix;
    D3DVIEWPORT9 viewport;
    unsigned char unknown0E4[4];
    float viewOffsetX, viewOffsetY;
    SceneVector extraOffset;
    DWORD fogStart, fogEnd;
    unsigned char unknown104[0x10];
    DWORD fogColor;

    void Apply3DView();
};
typedef char SceneRenderCameraSize[(sizeof(SceneRenderCamera) == 0x118) ? 1 : -1];
typedef char SceneRenderCameraFogStart[(offsetof(SceneRenderCamera, fogStart) == 0xFC) ? 1 : -1];

int __stdcall DrawSceneSecondary(SceneFlashOwner *scene);
int __fastcall SceneSecondaryDrawCallback(void *scene);
}
