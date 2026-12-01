#pragma once

#include "OpusWave10.hpp"
#include "GuiStageCleanup.hpp"
#include "ZeroCallMedium2.hpp"

struct StageBgMini;

namespace th128 {

struct SceneFlashOwner {
    unsigned int ownerFlags;
    unsigned int unknown004;
    ChainElem *calcElement;
    ChainElem *drawElement;
    unsigned char *stageData;
    unsigned int *stageInstances;
    unsigned char *stageCommands;
    unsigned char *stageObjects;
    unsigned char unknown020[0x18];
    ZunTimer stageTimer;
    unsigned char unknown04C[0x48];
    unsigned int field094;
    unsigned char unknown098[0x48];
    unsigned int field0E0;
    unsigned char unknown0E4[0xE0];
    AnmResource *stageResource;
    void *backgroundData;
    GuiVmStorage worldVms[8];
    float cameraDistanceSquared;
    unsigned char unknown2910[0x24];
    GuiVmStorage overlayVms[3];
    unsigned char unknown37EC[0x0C];
    unsigned int flags;
    ZunTimer timer;
    unsigned int resourceFlags;
    unsigned int unknown3814;
    StageBgMini *background;
    unsigned char unknown381C[0x20];
    ChainElem *secondaryElement;
    void *rawStageData;
    int rawStageDataSize;
    Zc2CameraSlot camera;

    int LoadStd(const char *path);
    int Initialize(const char *path);
    int Calc();
    int Draw();
    ~SceneFlashOwner();
};

typedef char SceneFlashFlagsOffset[(offsetof(SceneFlashOwner, flags) == 0x37F8) ? 1 : -1];
typedef char SceneFlashBackgroundOffset[(offsetof(SceneFlashOwner, background) == 0x3818) ? 1 : -1];
typedef char SceneFlashMessageOffset[(offsetof(SceneFlashOwner, rawStageData) == 0x3840) ? 1 : -1];

typedef char SceneFlashTimerOffset[(offsetof(SceneFlashOwner, stageTimer) == 0x38) ? 1 : -1];
typedef char SceneFlashCameraOffset[(offsetof(SceneFlashOwner, camera) == 0x3848) ? 1 : -1];
typedef char SceneFlashAllocationSize[(sizeof(SceneFlashOwner) == 0x3960) ? 1 : -1];

extern SceneFlashOwner *g_SceneFlashOwner;
void StartSceneFlash30();

} // namespace th128
