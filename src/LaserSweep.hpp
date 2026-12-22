#pragma once

#include "ZunMath.hpp"

struct CoreFloat3;

namespace th128 {
struct LaserSweepSource {
    unsigned char unknown000[0x24C];
    float turn;                                 // +0x24C
};

struct LaserSweepNode {
    unsigned char unknown000[8];
    LaserSweepNode *next;                       // +0x08
    int state;                                  // +0x0C
    int type;                                   // +0x10
    unsigned char unknown014[4];
    int timerCurrent;                           // +0x18
    unsigned char unknown01C[0x50 - 0x1C];
    ZunVec3 position;                           // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                                // +0x68
    float length;                               // +0x6C
    unsigned char unknown070[0x5D8 - 0x70];
    float aim;                                  // +0x5D8
    unsigned char unknown5DC[0x5F0 - 0x5DC];
    int lineFrames;                             // +0x5F0
    unsigned char unknown5F4[0x934 - 0x5F4];
    int unknown934;                             // +0x934
    unsigned char unknown938[0xD2C - 0x938];
    unsigned int beamColor;                     // +0xD2C
    unsigned char unknownD30[0xDE8 - 0xD30];
    unsigned int beamFlags;                     // +0xDE8
};

// The laser manager's list and its saved cursor.
struct LaserSweepMgr {
    unsigned char unknown000[0x18];
    LaserSweepNode *head;                       // +0x18
    unsigned char unknown01C[0x5FC - 0x1C];
    LaserSweepNode *cursor;                     // +0x5FC

    LaserSweepNode *First() { cursor = head; return cursor; }
    LaserSweepNode *Next()
    {
        if (cursor == 0)
            return 0;
        cursor = cursor->next;
        return cursor;
    }
};

int __stdcall LaserSweepOverlap(const CoreFloat3 *position, float angle, float width,
    float length);                              // 0x0043C8F0
int __stdcall LaserSweepUpdate(const LaserSweepSource *source);    // 0x0042EF60
}

extern th128::LaserSweepMgr *g_LaserSweepMgr;   // 0x004B8A60
