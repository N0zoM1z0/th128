#include "AnmManager.hpp"
#include "Supervisor.hpp"
#include "ZunMath.hpp"
#include <d3d9.h>

struct ScreenQuadVertex {
    ZunVec3 position;
    DWORD color;
    float u, v;
};
ScreenQuadVertex g_ScreenQuadVertices[4];
AnmManager *g_AnmManager;
Supervisor g_Supervisor;

void InitializeAnimationRenderer();

extern "C" int __stdcall SupervisorScreenQuadProbe()
{
    InitializeAnimationRenderer();
    return g_ScreenQuadVertices[0].color;
}
