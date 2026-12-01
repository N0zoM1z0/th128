#pragma once

#include "SceneSecondaryDraw.hpp"

namespace th128 {

struct SceneObjectPart {
    short type, size, scriptIndex, vmIndex;
    SceneVector position;
    float width, height;
};

struct SceneObject {
    short id;
    signed char layer;
    unsigned char flags;
    SceneVector position, size;
};

struct SceneInstance {
    short objectIndex;
    unsigned short flags;
    SceneVector position;
};

typedef char SceneObjectHeaderSize[(sizeof(SceneObject) == 0x1C) ? 1 : -1];
typedef char SceneObjectPartSize[(sizeof(SceneObjectPart) == 0x1C) ? 1 : -1];
typedef char SceneInstanceSize[(sizeof(SceneInstance) == 0x10) ? 1 : -1];

int __fastcall CullSceneObject(const SceneObject *object, const SceneVector *instancePosition,
    float distanceSquared, const SceneRenderCamera *camera);

int __stdcall DrawSceneLayer(SceneFlashOwner *scene, int layer);
}
