#include "SceneFlash.hpp"

#include <new>

namespace th128 {
// 0x00403A30: destroy and free a scene flash owner, returning the pointer.
SceneFlashOwner *DeleteSceneFlashOwner(SceneFlashOwner *scene)
{
    scene->~SceneFlashOwner();
    ::operator delete(scene);
    return scene;
}

// 0x00403A50: destroy and free a scene flash owner when present.
void DestroySceneFlashOwner(SceneFlashOwner *scene)
{
    if (scene != 0) {
        scene->~SceneFlashOwner();
        ::operator delete(scene);
    }
}
}
