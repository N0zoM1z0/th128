#include "../src/SceneRingEffect.hpp"
#include "../src/AnmDraw.hpp"
extern "C" int __stdcall SceneRingEffectProbe(AnmVm *vm,
    int (__fastcall **callbacks)(AnmVm *), AnmManager *manager,
    th128::Aw3Vec2 *points, unsigned int *colors, int count, Rng *rng) {
    callbacks[0] = th128::SceneRingEffectUpdate;
    callbacks[1] = th128::SceneRingEffectDraw;
    int result = th128::SceneRingEffectUpdate(vm);
    result += th128::SceneRingEffectDraw(vm);
    AnmDrawLeaf::ApplyState(vm, manager);
    result += th128::DrawSceneRingLine(points, colors, count);
    result += rng->GetU32();
    return result;
}
