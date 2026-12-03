#include "AnmManager.hpp"
#include "Chain.hpp"

namespace th128 {
int __fastcall ClearSceneCompositeTarget(void *arg);
int __fastcall ResetSceneViewOffset(void *arg);
int __fastcall DrawSceneCompositeFirst(void *arg);
int __fastcall DrawSceneCompositeSecond(void *arg);
int __fastcall DrawSceneCompositeFinal(void *arg);
}

extern "C" void __stdcall SupervisorDrawSceneTailProbe(ChainCallback *out, AnmManager *manager, AnmVm *vm, unsigned int layer)
{
    out[0] = th128::ClearSceneCompositeTarget;
    out[1] = th128::ResetSceneViewOffset;
    out[2] = th128::DrawSceneCompositeFirst;
    out[3] = th128::DrawSceneCompositeSecond;
    out[4] = th128::DrawSceneCompositeFinal;
    vm->Draw(manager);
    manager->DrawVmGroup(layer);
    manager->FlushSpriteBatch();
}
