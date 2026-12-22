// The draw path is reached from AnmVm::Draw; the probe supplies a caller.
#include "../src/AnmDraw.hpp"
#include "../src/AnmManager.hpp"
#include "../src/AnmViewport.hpp"
#include "../src/Supervisor.hpp"

namespace AnmDrawLeaf
{
    int __stdcall WorldFogSprite(AnmVm *, AnmManager *);
}

Supervisor g_Supervisor;
AnmManager *g_AnmManager;
AnmSpriteViewport *g_AnmSpriteViewport;
float g_AnmProjectedFogStart;
ZunVec3 g_AnmProjectedFogColor;
ZunVec3 g_AnmWorldFogEye;

extern "C" int __stdcall AnmWorldFogProbe(AnmVm *vm)
{
    return AnmDrawLeaf::WorldFogSprite(vm, g_AnmManager);
}
