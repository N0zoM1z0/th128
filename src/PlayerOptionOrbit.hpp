#pragma once
#include "AnmManager.hpp"
#include "PlayerOptions.hpp"
// Partial player/option views from the original JP target; names remain provisional.
namespace th128 {
struct PlayerOptionOrbitOwner {
    unsigned char unknown000[0xED8];
    PlayerOptionFixedPosition position;
    unsigned char unknownEE0[0x10];
    PlayerOptionFloatPosition motion;
    unsigned char unknownEF8[4];
    PlayerOptionFloatPosition direction;
    unsigned char unknownF04[0x4397C - 0xF04];
    float optionAngle;
    unsigned char unknown43980[0x43A88 - 0x43980];
    int focused;
};
struct PlayerOptionOrbitPoint {
    float x, y;
    void SetPolar(float angle, float radius);
};
// Both placement paths reserve a third component for the polar result.
struct PlayerOptionOrbitPoint3 : PlayerOptionOrbitPoint { float z; };
struct PlayerOptionOrbitSettings { float angle, radius; };
struct PlayerOptionOrbitState {
    unsigned char unknown000[0x1C];
    PlayerOptionOrbitSettings orbit[2];
    unsigned char unknown02C[0x54 - 0x2C];
    PlayerOptionFixedPosition position;
    unsigned char unknown05C[0xA8 - 0x5C];
    float heading;
    unsigned char unknown0AC[0xD0 - 0xAC];
    int index;
    int needsReset;
    unsigned int wrapFlags;
    void UpdateOrbit();
    void UpdateWrappedOrbit();
    inline void PlaceAroundPlayer(float angle, float radius);
};
extern PlayerOptionOrbitOwner *g_PlayerOptionOrbit;
}
