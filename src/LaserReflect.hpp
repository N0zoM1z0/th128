#pragma once

#include "EnemyExtension.hpp"
#include "ZunMath.hpp"

namespace th128 {
// Slot 19 of the line laser: the wall-bounce command (bit 0x40).
struct LaserReflect {
    virtual int Reflect();                      // 0x0042B2E0

    unsigned char unknown004[0x50 - 4];
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    float length;                               // +0x6C
    unsigned char unknown070[0x1B8 - 0x70];
    float bounceSpeed;                          // +0x1B8
    unsigned char unknown1BC[0x1E0 - 0x1BC];
    unsigned int walls;                         // +0x1E0: 1 top, 2 bottom, 4 left, 8 right
    unsigned char unknown1E4[0x598 - 0x1E4];
    unsigned int commands;                      // +0x598
    unsigned char unknown59C[0x5C0 - 0x59C];
    EnemyLaserLinePacket shot;                  // +0x5C0; field374 is the bounce sound
};
}
