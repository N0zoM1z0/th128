// The family link of anm-draw-context.cpp with one more, unaligned caller for
// each projected and world leaf. AnmVm::Draw aligns its own frame, and C2 then
// lets a leaf called only from it rely on that; the originals align themselves.
#include "anm-draw-context.cpp"

namespace AnmDrawLeaf
{
    int __stdcall ProjectedSprite(AnmVm *vm, AnmManager *manager);
    int __stdcall ProjectedFogSprite(AnmManager *manager, AnmVm *vm);
    int __stdcall WorldFogSprite(AnmManager *manager, AnmVm *vm);
    int __stdcall WorldMatrixSprite(AnmVm *vm, AnmManager *manager);
}

typedef int(__stdcall *LeafRoutine)(AnmManager *manager, AnmVm *vm);

static int __stdcall CallProjected(AnmManager *manager, AnmVm *vm) { return AnmDrawLeaf::ProjectedSprite(vm, manager); }
static int __stdcall CallProjectedFog(AnmManager *manager, AnmVm *vm) { return AnmDrawLeaf::ProjectedFogSprite(manager, vm); }
static int __stdcall CallWorldFog(AnmManager *manager, AnmVm *vm) { return AnmDrawLeaf::WorldFogSprite(manager, vm); }
static int __stdcall CallWorldMatrix(AnmManager *manager, AnmVm *vm) { return AnmDrawLeaf::WorldMatrixSprite(vm, manager); }
static int __stdcall CallPixelAligned(AnmManager *manager, AnmVm *vm) { return AnmDrawLeaf::PixelAlignedSprite(vm, manager); }

extern "C" int __stdcall AnmDrawLeafProbe(AnmManager *manager, DrawVmRoutine *drawVm,
    DrawLayerRoutine *drawLayer, LeafRoutine *leaves)
{
    leaves[0] = CallProjected;
    leaves[1] = CallProjectedFog;
    leaves[2] = CallWorldFog;
    leaves[3] = CallWorldMatrix;
    leaves[4] = CallPixelAligned;
    return AnmDrawProbe(manager, drawVm, drawLayer);
}
