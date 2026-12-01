#include "../src/SceneFlash.hpp"
namespace th128 {
int __fastcall SceneCalcProbeCallback(void *scene) {
    return static_cast<SceneFlashOwner *>(scene)->Calc();
}
}
extern "C" void __stdcall SceneCalcProbe(th128::SceneFlashOwner *scene, ChainElem *entry) {
    entry->SetCallback(th128::SceneCalcProbeCallback);
    entry->arg = scene;
}
