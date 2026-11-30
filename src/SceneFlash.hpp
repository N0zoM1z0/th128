#pragma once

#include "OpusWave10.hpp"

namespace th128 {

struct SceneFlashOwner {
    unsigned char unknown0000[0x37F8];
    unsigned int flags;
    ZunTimer timer;
};

extern SceneFlashOwner *g_SceneFlashOwner;
void StartSceneFlash30();

} // namespace th128
