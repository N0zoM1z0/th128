#pragma once
#include "AnmVm.hpp"
#include "Rng.hpp"
#include "ZunTimer.hpp"
#include "AnmWave3.hpp"
namespace th128 {
struct SceneRingPoint {
    float x, y;
    void SetPolar(float angle, float radius);
};
union SceneRingColor {
    unsigned int argb;
    unsigned char bytes[4];
};
// TH128-local view shared by the red and green ring callbacks.
struct SceneRingEffectData {
    SceneRingPoint points[16];
    SceneRingColor colors[16];
    float angle;
    ZunTimer timer;
};
int DrawSceneRingLine(const Aw3Vec2 *points, const unsigned int *colors, int count);
int __fastcall SceneRingEffectUpdate(AnmVm *vm);
int __fastcall SceneRingEffectDraw(AnmVm *vm);
extern Rng g_SceneRingRng;
typedef char RingTimerOffset[(offsetof(SceneRingEffectData, timer) == 0xC4) ? 1 : -1];
typedef char RingDataSize[(sizeof(SceneRingEffectData) == 0xD8) ? 1 : -1];
}
