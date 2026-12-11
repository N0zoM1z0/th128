#include "../src/AnmDraw.hpp"

#include <windows.h>

extern "C" int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int);
namespace AnmDrawLeaf {
int __stdcall TriangleFan(AnmVm *, AnmManager *, const void *, int);
}

// Non-runnable link context: WinMain owns device setup; the real triangle fan
// keeps both the global and the explicit renderer receiver of FlushSpriteBatch.
extern "C" int __stdcall AppDeviceProbe(HINSTANCE instance, AnmVm *vm, AnmManager *manager,
                                         const void *vertices, int vertexCount)
{
    if (vm != 0)
        return AnmDrawLeaf::TriangleFan(vm, manager, vertices, vertexCount);
    return WinMain(instance, 0, 0, SW_SHOWDEFAULT);
}
