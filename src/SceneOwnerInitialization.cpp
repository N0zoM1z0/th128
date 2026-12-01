#include "SceneFlash.hpp"
#include "GameErrorContext.hpp"
#include "PostPresentUpdates.hpp"

namespace th128 {
extern SceneFlashOwner *g_ScenePrimaryOwner;
int __fastcall SceneCalcCallback(void *scene) {
    return static_cast<SceneFlashOwner *>(scene)->Calc();
}
int __fastcall SceneDrawCallback(void *scene) {
    return static_cast<SceneFlashOwner *>(scene)->Draw();
}
int __fastcall SceneSecondaryDrawCallback(void *scene);

int SceneFlashOwner::Initialize(const char *path) {
    resourceFlags = g_CurrentReplayStage;
    g_ScenePrimaryOwner = this;
    if (LoadStd(path) != 0) {
        g_GameErrorContext.Fatal("\x83X\x83" "e\x81[\x83W\x83" "f\x81[\x83^\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xdc\x82\xb9\x82\xf1\x81" "B\x83" "f\x81[\x83^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    camera = g_Zc2Cameras[2];
    camera.pos = Zc2Vec3(0.0f, 0.0f, -600.0f);
    camera.at = Zc2Vec3(0.0f, 300.0f, 600.0f);
    camera.up = Zc2Vec3(0.0f, 1.0f, 0.0f);
    camera.offset = Zc2Vec3(0.0f, 0.0f, 0.0f);
    cameraDistanceSquared = 3100.0f * 3100.0f;
    ChainElem *calc = new ChainElem();
    calc->SetCallback(SceneCalcCallback);
    calc->arg = this;
    calc->flags = (calc->flags & ~2u) | 1u;
    g_Chain->RegisterCalc(calc, 13);
    calcElement = calc;
    ChainElem *draw = new ChainElem();
    draw->SetCallback(SceneDrawCallback);
    draw->arg = this;
    draw->flags = (draw->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(draw, 2);
    drawElement = draw;
    ChainElem *secondary = new ChainElem();
    secondary->SetCallback(SceneSecondaryDrawCallback);
    secondary->arg = this;
    secondary->flags = (secondary->flags & ~2u) | 1u;
    g_Chain->RegisterDraw(secondary, 5);
    secondaryElement = secondary;
    unknown3814 = 0;
    stageTimer.SetCurrent(0);
    flags |= 1;
    field094 = 0;
    field0E0 = 0;
    return 0;
}
}
