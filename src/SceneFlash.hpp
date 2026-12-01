#pragma once

#include "OpusWave10.hpp"
#include "GuiStageCleanup.hpp"
#include "ZeroCallMedium2.hpp"

struct StageBgMini;

namespace th128 {

struct ScenePhase { float x, y; };
struct SceneCamera {
    Zc2Vec3 pos, at, up, direction;
    unsigned char unknown030[0x0C];
    Zc2Vec3 offset;
    float fovOrFar;
    unsigned char unknown04C[0x9C];
    float viewOffsetX, viewOffsetY;
    Zc2Vec3 extraOffset;
    unsigned char unknown0FC[0x1C];
};

struct SceneFlashOwner {
    unsigned int ownerFlags;
    unsigned int unknown004;
    ChainElem *calcElement;
    ChainElem *drawElement;
    unsigned char *stageData;
    unsigned int *stageObjects;
    unsigned char *stageInstances;
    unsigned char *stageCommands;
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
    int scriptStopped;
    unsigned int backgroundColor;
    int overlayUpdated;
    Zc2Vec3 vec291C, vec2928;
    GuiVmStorage overlayVms[3];
    unsigned char unknown37EC[0x0C];
    unsigned int flags;
    ZunTimer timer;
    unsigned int resourceFlags;
    unsigned int unknown3814;
    StageBgMini *background;
    float minimumRadius, currentRadius;
    unsigned int unknown3824;
    ScenePhase phase;
    int distortionMode;
    unsigned int vmId3834, vmId3838;
    ChainElem *secondaryElement;
    void *rawStageData;
    int rawStageDataSize;
    SceneCamera camera;

    int LoadStd(const char *path);
    int Initialize(const char *path);
    int Calc();
    int UpdateBackgroundObjects();
    int Draw();
    ~SceneFlashOwner();
};

typedef char SceneFlashFlagsOffset[(offsetof(SceneFlashOwner, flags) == 0x37F8) ? 1 : -1];
typedef char SceneFlashBackgroundOffset[(offsetof(SceneFlashOwner, background) == 0x3818) ? 1 : -1];
typedef char SceneFlashMessageOffset[(offsetof(SceneFlashOwner, rawStageData) == 0x3840) ? 1 : -1];

typedef char SceneFlashTimerOffset[(offsetof(SceneFlashOwner, stageTimer) == 0x38) ? 1 : -1];
typedef char SceneFlashCameraOffset[(offsetof(SceneFlashOwner, camera) == 0x3848) ? 1 : -1];
typedef char SceneFlashAllocationSize[(sizeof(SceneFlashOwner) == 0x3960) ? 1 : -1];

typedef char SceneCameraSize[(sizeof(SceneCamera) == 0x118) ? 1 : -1];
typedef char SceneCameraDirectionOffset[(offsetof(SceneCamera, direction) == 0x24) ? 1 : -1];
typedef char SceneCameraViewOffset[(offsetof(SceneCamera, viewOffsetX) == 0xE8) ? 1 : -1];
typedef char SceneFlashOverlayOffset[(offsetof(SceneFlashOwner, overlayUpdated) == 0x2918) ? 1 : -1];
typedef char SceneFlashPhaseOffset[(offsetof(SceneFlashOwner, phase) == 0x3828) ? 1 : -1];

extern SceneCamera g_SceneCamera;
extern SceneFlashOwner *g_SceneFlashOwner;
void StartSceneFlash30();

} // namespace th128
