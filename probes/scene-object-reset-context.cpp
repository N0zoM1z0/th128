// The ANM VM update context plus the scene background reset.
#include "../src/SceneFlash.hpp"
namespace th128 { SceneFlashOwner *g_SceneFlashOwner; void ResetSceneBackgroundObjects(); }
extern "C" int __stdcall AnmVmUpdateProbe(AnmVm *vm);
extern "C" int __stdcall SceneObjectResetProbe(AnmVm *vm)
{
    th128::ResetSceneBackgroundObjects();
    return AnmVmUpdateProbe(vm);
}
