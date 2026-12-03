#include "AnmManager.hpp"
#include "AnmViewport.hpp"

namespace th128 {
int __fastcall DrawLayer31(AnmManager *manager);
}

typedef int (__fastcall *AnmDrawCallback)(AnmManager *);

extern "C" int __stdcall AnmLayer31Probe(AnmManager *manager, AnmSpriteViewport *viewport,
                                         unsigned int group, AnmDrawCallback *out)
{
    *out = th128::DrawLayer31;
    viewport->Set2DView();
    manager->FlushSpriteBatch();
    return manager->DrawVmGroup(group);
}
