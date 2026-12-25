#include "../src/SceneFlash.hpp"

extern "C" void __stdcall SceneCalcProbe(th128::SceneFlashOwner *, ChainElem *);
extern "C" unsigned int __stdcall SceneEffectFactoryProbe(void *);

namespace th128 {
int __stdcall ExecuteSceneScript(SceneFlashOwner *scene);
}
// The original aligns the script runner's own frame, so its caller must not be
// the only one the link can see.
int(__stdcall *volatile g_SceneScriptProbe)(th128::SceneFlashOwner *);

// Keep both the 17-column script allocations and the 16-column effect
// allocation visible to LTCG, without restricting the scene command stream.
extern "C" void __stdcall SceneScriptContextProbe(th128::SceneFlashOwner *scene, ChainElem *entry,
    unsigned int (__stdcall **createEffect)(void *)) {
    SceneCalcProbe(scene, entry);
    g_SceneScriptProbe = th128::ExecuteSceneScript;
    *createEffect = SceneEffectFactoryProbe;
}
