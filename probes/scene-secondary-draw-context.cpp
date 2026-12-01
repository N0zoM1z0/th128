#include "../src/SceneSecondaryDraw.hpp"

extern "C" void __stdcall SceneSecondaryDrawProbe(th128::SceneFlashOwner *scene, ChainElem *entry, th128::SceneRenderCamera *camera) {
    entry->SetCallback(th128::SceneSecondaryDrawCallback);
    entry->arg = scene;
    camera->Apply3DView();
}
