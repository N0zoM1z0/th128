#include "../src/SceneFlash.hpp"

extern "C" void __stdcall SceneCalcProbe(th128::SceneFlashOwner *, ChainElem *);
extern "C" unsigned int __stdcall SceneEffectFactoryProbe(void *);

// Keep both the 17-column script allocations and the 16-column effect
// allocation visible to LTCG, without restricting the scene command stream.
extern "C" void __stdcall SceneScriptContextProbe(th128::SceneFlashOwner *scene, ChainElem *entry,
    unsigned int (__stdcall **createEffect)(void *)) {
    SceneCalcProbe(scene, entry);
    *createEffect = SceneEffectFactoryProbe;
}
