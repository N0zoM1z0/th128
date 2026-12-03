#include "BulletPoolFrame.hpp"

extern "C" int __stdcall BulletFrameProbe(th128::BulletFrameOwner *);
extern "C" int __stdcall BulletPoolFrameProbe(th128::BulletPoolFrame *pool,
    th128::BulletFrameOwner *entry, ChainCallback *calcCallback)
{
    *calcCallback = th128::Ow22BulletCalc;
    int result = BulletFrameProbe(entry);
    result += th128::Ow22BulletCalc(pool);
    return pool->Update() + result;
}
