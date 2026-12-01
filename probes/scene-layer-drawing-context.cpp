#include "../src/SceneLayerDrawing.hpp"

extern "C" void __stdcall SceneLayerDrawingProbe(th128::SceneFlashOwner *scene,
    ChainElem *entry, th128::SceneRenderCamera *camera, int layer,
    th128::SceneObject *object, const th128::SceneVector *position, float distanceSquared) {
    entry->SetCallback(th128::SceneSecondaryDrawCallback);
    entry->arg = scene;
    camera->Apply3DView();
    th128::DrawSceneLayer(scene, layer);
    th128::CullSceneObject(object, position, distanceSquared, camera);
}
