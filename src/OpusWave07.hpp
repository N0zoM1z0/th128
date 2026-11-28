#pragma once

#include <math.h>

namespace th128 {

float __stdcall AddAngles(float angle, float offset); // 0x0046A660

// ---- 0x0040B3D0 / 0x0040B440: bullet wall reflections ----
struct Ow7Bullet {
    unsigned char pad000[0x9D8];
    float posX;         // +0x9D8
    unsigned char pad9DC[0x9F4 - 0x9DC];
    float angle;        // +0x9F4
    unsigned char pad9F8[0xEB8 - 0x9F8];
    unsigned int flags; // +0xEB8

    int ReflectLeftWall();
    int ReflectRightWall();
};

// ---- 0x0043C330 / 0x0043C3A0: angles between the player and a point ----
struct Ow7Vec2 {
    float x;
    float y;
};
struct Ow7Player {
    unsigned char pad000[0xECC];
    Ow7Vec2 pos;        // +0xECC

    float AngleToPoint(const Ow7Vec2 *point);
};
extern Ow7Player *g_Ow7Player; // 0x004B8A80
float __fastcall Ow7AngleFromPointToPlayer(const Ow7Vec2 *point);

} // namespace th128
