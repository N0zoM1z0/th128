#include "../src/SceneEffectFactory.hpp"
extern "C" unsigned int __stdcall SceneEffectFactoryProbe(void *context) {
    return th128::g_SceneEffectDefinition.Create(context).id;
}
#include "../src/AnmDraw.hpp"
#include "../src/AnmWave3.hpp"
namespace th128 {
int __fastcall SceneEffectEmissionCallback(AnmVm *);
int __fastcall SceneEffectEmissionDrawCallback(AnmVm *);
}
extern "C" unsigned int __stdcall SceneEffectEmissionGraphicsProbe(void *context,
    th128::SceneEffectDefinition *registration, AnmVm *vm,
    int (__fastcall **drawSlot)(AnmVm *), AnmManager *manager,
    const float *geometry, int segments, const unsigned int *colors) {
    registration->update = th128::SceneEffectEmissionCallback;
    *drawSlot = th128::SceneEffectEmissionDrawCallback;
    unsigned int result = th128::g_SceneEffectDefinition.Create(context).id;
    result += th128::SceneEffectEmissionCallback(vm);
    result += th128::SceneEffectEmissionDrawCallback(vm);
    AnmDrawLeaf::ApplyState(vm, manager);
    result += reinterpret_cast<th128::Aw3AnmManager *>(manager)->DrawFilledCircle(
        geometry[0], geometry[1], geometry[2], geometry[3], segments, colors[0], colors[1]);
    return result;
}
