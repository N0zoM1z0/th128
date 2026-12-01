#include "../src/BulletFrame.hpp"
extern "C" int __stdcall BulletFrameProbe(th128::BulletFrameOwner *bullet) {
    return bullet->Update();
}
