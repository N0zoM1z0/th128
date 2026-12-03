// Keep the chain callback address and the real draw-group manager argument live.
#include "BulletPoolFrame.hpp"
#include "AnmManager.hpp"

extern "C" int __stdcall BulletPoolDrawProbe(th128::BulletPoolFrame *pool,
                                              ChainCallback *drawCallback,
                                              AnmManager *manager, unsigned int group)
{
    *drawCallback = th128::Ow22BulletDraw;
    const int result = th128::Ow22BulletDraw(pool);
    return result + manager->DrawVmGroup(group);
}
