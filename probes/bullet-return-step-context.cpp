#include "../src/BulletFrame.hpp"

extern "C" int __stdcall BulletReturnStepProbe(th128::BulletFrameOwner *bullet)
{
    return bullet->StepExFlag20000();
}
