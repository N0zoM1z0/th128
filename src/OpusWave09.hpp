#pragma once

#include "SoundManager.hpp"
#include "OneCallBatch1.hpp"
#include "BulletHelpers.hpp"

namespace th128 {

struct Ow9GameGlobals {
    unsigned char pad00[0x88];
    double resumeTime;   // +0x88 (0x004B4D48)
    unsigned char pad90[0xAC - 0x90];
    int iceGauge;        // +0xAC (0x004B4D6C)
};
extern Ow9GameGlobals g_Ow9Game; // 0x004B4CC0

// ---- 0x0041F410: add to the ice gauge with 3000/10000 milestone sounds ----
void __stdcall Ow9AddIceGauge(int amount);

// ---- 0x004371B0: leave the pause menu ----
struct Ow9GameplayState {
    unsigned char pad00[0x60];
    unsigned int flags;  // +0x60
    unsigned char pad64[0x74 - 0x64];
    int isReplay;        // +0x74
};
extern Ow9GameplayState *g_Ow9Gameplay; // 0x004B8954
struct Ow9Gui {
    unsigned char pad0000[0x5A1C];
    Oc1GuiPanel *panel;  // +0x5A1C
};
extern Ow9Gui *g_Ow9Gui;                // 0x004B8950
extern float g_Ow9TimeScale;            // 0x004B6F58
extern int g_Ow9InputMode;              // 0x004D59E8
double Ow9GetElapsedSeconds();          // 0x00455160
void Ow9ResumeAllSoundBuffers();        // 0x00439EF0
struct Ow9PauseMenu {
    unsigned char pad000[0x200];
    int savedInputMode;  // +0x200
    unsigned char pad204[0x2D8 - 0x204];
    float savedTimeScale; // +0x2D8

    void Resume();
};

// ---- 0x0040B6B0: wrap a bullet across the playfield edges ----
struct Ow9BulletSprite {
    unsigned char pad00[0x34];
    float height; // +0x34
    float width;  // +0x38
};
struct Ow9Bullet {
    unsigned char pad000[0x430];
    Ow9BulletSprite *sprite;  // +0x430
    unsigned char pad434[0x9D8 - 0x434];
    BulletBoundsCheck pos;    // +0x9D8 (IsOutOfBounds 0x004085D0)
    unsigned char pad9E0[0xA20 - 0x9E0];
    unsigned int exFlags;     // +0xA20
    unsigned char padA24[0xA38 - 0xA24];
    int wrapSfx;              // +0xA38
    unsigned char padA3C[0xF40 - 0xA3C];
    int wrapCount;            // +0xF40
    int wrapLimit;            // +0xF44
    unsigned int wrapSides;   // +0xF48

    int WrapAround();
};

} // namespace th128
