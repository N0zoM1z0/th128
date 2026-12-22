#pragma once

#include "AnmVm.hpp"
#include "ZunMath.hpp"
#include "ZunTimer.hpp"

namespace th128 {
// The infinite laser's update slot: a fixed beam that grows, holds and shrinks.
struct LaserInfiniteFrame {
    virtual int Update();                       // slot 4, 0x0042D770

    unsigned char unknown004[0x0C - 4];
    int phase;                                  // +0x0C: 3 grow line, 4 widen, 2 hold, 5 shrink
    unsigned char unknown010[0x14 - 0x10];
    ZunTimer phaseTimer;                        // +0x14
    unsigned char unknown028[0x50 - 0x28];
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    float length;                               // +0x6C
    float width;                                // +0x70
    float speed;                                // +0x74
    float trimmed;                              // +0x78
    unsigned char unknown07C[0x1EC - 0x7C];
    ZunTimer delay;                             // +0x1EC
    unsigned char unknown200[0x598 - 0x200];
    unsigned int commands;                      // +0x598
    unsigned char unknown59C[0x5B4 - 0x59C];
    int protectedFrames;                        // +0x5B4
    unsigned char unknown5B8[0x5CC - 0x5B8];
    ZunVec3 velocity;                           // +0x5CC
    unsigned char unknown5D8[0x5DC - 0x5D8];
    float spin;                                 // +0x5DC
    float targetLength;                         // +0x5E0
    unsigned char unknown5E4[0x5E8 - 0x5E4];
    float targetWidth;                          // +0x5E8
    unsigned char unknown5EC[0x5F0 - 0x5EC];
    int lineFrames;                             // +0x5F0
    int widenFrames;                            // +0x5F4
    int holdFrames;                             // +0x5F8
    int shrinkFrames;                           // +0x5FC
    unsigned char unknown600[0x618 - 0x600];
    unsigned int followBoss : 1;                // +0x618
    unsigned char unknown61C[0x938 - 0x61C];
    AnmVm beam;                                 // +0x938
    AnmVm tip;                                  // +0xE20
};
}
