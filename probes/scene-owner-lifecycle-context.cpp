#include "../src/SceneFlash.hpp"
#include "../src/AsciiInfCore.hpp"
#include "../src/AnmResource.hpp"

extern "C" void __stdcall SceneOwnerLifecycleProbe(
    th128::SceneFlashOwner *scene, StageBgMini *background,
    AnmResource *resource, ChainElem *entry, Chain *chain) {
    delete scene;
    background->Cleanup();
    resource->Release();
    chain->CutImpl(entry);
}
