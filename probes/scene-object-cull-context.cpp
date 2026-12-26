#include "../src/SceneLayerDrawing.hpp"

// The original keeps the camera as a real parameter although its only
// remaining caller, the layer drawing, passes a fixed address. This stands for
// a second caller with its own camera. Like the first it calls from a loop, so
// VC10 aligns the caller and CullSceneObject does not align itself.
static __declspec(noinline) int CountCulledProbe(const th128::SceneObject *objects,
    const th128::SceneVector *positions, float distanceSquared,
    const th128::SceneRenderCamera *camera, int count) {
    int culled = 0;
    for (int i = 0; i < count; ++i)
        culled += th128::CullSceneObject(&objects[i], &positions[i], distanceSquared, camera);
    return culled;
}

extern "C" int __stdcall SceneObjectCullProbe(th128::SceneFlashOwner *scene,
    ChainElem *entry, th128::SceneRenderCamera *camera, int layer,
    th128::SceneObject *objects, const th128::SceneVector *positions,
    float distanceSquared) {
    entry->SetCallback(th128::SceneSecondaryDrawCallback);
    entry->arg = scene;
    camera->Apply3DView();
    th128::DrawSceneLayer(scene, layer);
    return CountCulledProbe(objects, positions, distanceSquared, camera, layer);
}
