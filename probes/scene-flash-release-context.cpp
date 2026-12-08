// The existing scene owner lifecycle context plus the flash owner deletions.
#include "../src/SceneFlash.hpp"
#include "../src/AsciiInfCore.hpp"
#include "../src/AnmResource.hpp"
namespace th128 {
SceneFlashOwner *DeleteSceneFlashOwner(SceneFlashOwner *scene);
void DestroySceneFlashOwner(SceneFlashOwner *scene);
}
extern "C" void __stdcall SceneOwnerLifecycleProbe(
    th128::SceneFlashOwner *scene, StageBgMini *background,
    AnmResource *resource, ChainElem *entry, Chain *chain);
extern "C" void __stdcall SceneFlashReleaseProbe(
    th128::SceneFlashOwner *scene, th128::SceneFlashOwner *other, StageBgMini *background,
    AnmResource *resource, ChainElem *entry, Chain *chain)
{
    th128::DeleteSceneFlashOwner(scene);
    th128::DestroySceneFlashOwner(other);
    SceneOwnerLifecycleProbe(scene, background, resource, entry, chain);
}
