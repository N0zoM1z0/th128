#include "scene-layer-drawing-context.cpp"
#include "../src/AnmViewport.hpp"

namespace th128 {
int __fastcall SceneMainDrawProbeCallback(void *scene) {
    return static_cast<SceneFlashOwner *>(scene)->Draw();
}
}

extern "C" void __stdcall SceneMainDrawProbe(th128::SceneFlashOwner *scene,
    ChainElem *mainEntry, ChainElem *secondaryEntry, th128::SceneRenderCamera *camera,
    int layer, th128::SceneObject *object, const th128::SceneVector *position,
    float distanceSquared, th128::Ow10ScreenEffect *effect0, th128::Ow10ScreenEffect *effect1,
    ChainCallback callback) {
    mainEntry->SetCallback(th128::SceneMainDrawProbeCallback);
    mainEntry->arg = scene;
    SceneLayerDrawingProbe(scene, secondaryEntry, camera, layer, object, position, distanceSquared);
    reinterpret_cast<AnmSpriteViewport *>(camera)->Set2DView();
    effect0->Start(layer, layer + 1, layer + 2, layer + 3, layer + 4, layer + 5);
    effect1->Start(layer + 1, layer, layer + 3, layer + 2, layer + 5, layer + 4);
    g_Chain->CreateAndRegisterCalcImmediate(callback, effect0, layer);
    g_Chain->CreateAndRegisterDrawImmediate(callback, effect1, layer + 1);
}
