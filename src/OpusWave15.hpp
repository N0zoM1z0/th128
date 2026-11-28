#pragma once

#include <math.h>

namespace th128 {

float __stdcall NormalizeAngle(float angle);                       // 0x0046A700
float __stdcall Ow15ShortestAngleDifference(float target, float current); // 0x00432CC0

// Normalised angle value type; out-of-line operators are per-TU copies.
struct Ow15Angle {
    float value;

    Ow15Angle() {}
    Ow15Angle(float v);                               // 0x00432B70
    Ow15Angle operator+(float delta) const;           // 0x0043E160
    Ow15Angle operator/(float divisor) const;         // 0x00432B90
    Ow15Angle &operator+=(const Ow15Angle &other);    // 0x00432BB0
    Ow15Angle operator-(const Ow15Angle &other) const; // 0x00432B40
};

// ---- 0x00440690: gravity step for a falling piece ----
struct Ow15Bomb {
    unsigned char pad00[0x3C];
    int active; // +0x3C
};
extern Ow15Bomb *g_Ow15Bomb; // 0x004B892C
struct Ow15Vec2 {
    float x;
    float y;

    float Angle() const { return (float)atan2((double)y, (double)x); }
    float Length() const { return sqrtf(y * y + x * x); }
};
struct Ow15Faller {
    unsigned char pad00[0x20];
    Ow15Vec2 vel;   // +0x20
    unsigned char pad28[4];
    float speed;    // +0x2C
    float heading;  // +0x30
    unsigned char pad34[0x48 - 0x34];
    int state;      // +0x48
    unsigned char pad4C[0x70 - 0x4C];
    float accelX;   // +0x70

    int ApplyGravity();
};

} // namespace th128
