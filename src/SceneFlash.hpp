#pragma once

#include "OpusWave10.hpp"
#include "GuiStageCleanup.hpp"

struct StageBgMini;

namespace th128 {

struct SceneFlashOwner {
    unsigned int ownerFlags;
    unsigned int unknown004;
    ChainElem *calcElement;
    ChainElem *drawElement;
    void *stageData;
    unsigned char unknown014[0x1B4];
    void *backgroundData;
    GuiVmStorage worldVms[8];
    unsigned char unknown290C[0x28];
    GuiVmStorage overlayVms[3];
    unsigned char unknown37EC[0x0C];
    unsigned int flags;
    ZunTimer timer;
    unsigned int resourceFlags;
    unsigned int unknown3814;
    StageBgMini *background;
    unsigned char unknown381C[0x20];
    ChainElem *secondaryElement;
    void *messageData;

    ~SceneFlashOwner();
};

typedef char SceneFlashFlagsOffset[(offsetof(SceneFlashOwner, flags) == 0x37F8) ? 1 : -1];
typedef char SceneFlashBackgroundOffset[(offsetof(SceneFlashOwner, background) == 0x3818) ? 1 : -1];
typedef char SceneFlashMessageOffset[(offsetof(SceneFlashOwner, messageData) == 0x3840) ? 1 : -1];

extern SceneFlashOwner *g_SceneFlashOwner;
void StartSceneFlash30();

} // namespace th128
