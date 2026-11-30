#include "SceneFlash.hpp"

namespace th128 {

void StartSceneFlash30() {
    SceneFlashOwner *owner = g_SceneFlashOwner;
    Ow10CreateScreenEffect(2, 30, 0, 0, 0, 11);
    owner->timer.SetCurrent(30);
    owner->flags |= 2;
}

} // namespace th128
