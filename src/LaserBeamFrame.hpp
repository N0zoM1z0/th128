#pragma once

#include "ZunMath.hpp"
#include "ZunTimer.hpp"

namespace th128 {
// Update slot of the beam laser (vtable 0x004A2D54): a band of parallel rays,
// each of which stops at whatever blocks it.
struct LaserBeamFrame {
    virtual int Update();                       // slot 4, 0x00432260

    unsigned char unknown004[0x14 - 4];
    ZunTimer timer;                             // +0x14
    unsigned char unknown028[0x50 - 0x28];
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    float length;                               // +0x6C
    float width;                                // +0x70
    unsigned char unknown074[0x7C - 0x74];
    unsigned char finished;                     // +0x7C
    unsigned char unknown07D[0x5CC - 0x7D];
    ZunVec3 velocity;                           // +0x5CC
    unsigned char unknown5D8[0x5DC - 0x5D8];
    float spin;                                 // +0x5DC
    unsigned char unknown5E0[0x5E4 - 0x5E0];
    float targetWidth;                          // +0x5E4
    unsigned char unknown5E8[0x5F0 - 0x5E8];
    float startDistance;                        // +0x5F0
    int shrinkTime;                             // +0x5F4
    unsigned int followBoss : 1;                // +0x5F8
    unsigned char unknown5FC[0xDFC - 0x5FC];
    float cachedWidth;                          // +0xDFC, width of the profile
    float lengths[512];                         // +0xE00, reach of each ray
    float offsets[512];                         // +0x1600, start of each ray
};
}
