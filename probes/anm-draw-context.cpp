// Non-runnable linked context for AnmVm::Draw and its leaves. C2 compiles
// only functions reachable from the entry with the frame alignment analysis,
// so the leaves are reached through Draw. Draw has more than twenty callers in
// the original, each calling it once; a few single-call routes stand for them.
#include "../src/AnmDraw.hpp"
#include "../src/AnmHelpers.hpp"
#include "../src/AnmManager.hpp"
#include "../src/AnmViewport.hpp"
#include "../src/Supervisor.hpp"

// Defined here and not through anm-core-context.cpp: that probe stores the
// address of g_AnmManager, after which C2 lets vertex stores alias it.
Supervisor g_Supervisor;
AnmManager *g_AnmManager;
struct AnmPauseStateView;
AnmPauseStateView *g_AnmPauseState;
AnmSpriteViewport *g_AnmSpriteViewport;
float g_AnmProjectedFogStart;
ZunVec3 g_AnmProjectedFogColor;
ZunVec3 g_AnmWorldFogEye;

typedef void(__stdcall *DrawVmRoutine)(AnmVm *);
typedef int (AnmManager::*DrawLayerRoutine)();

extern "C" int __stdcall AnmDrawProbe(AnmManager *manager, DrawVmRoutine *drawVm,
    DrawLayerRoutine *drawLayer)
{
    *drawVm = AnmHelpers::DrawSingleVm;
    *drawLayer = &AnmManager::DrawLayer0;
    return manager->DrawLayer1();
}
