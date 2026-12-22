#pragma once
#include "AnmVm.hpp"

namespace th128 {
// Spawn parameters of the beam laser (0x354 bytes); only the fields read by
// the spawn slot are named.
struct LaserBeamParams
{
    ZunVec3 position;                   // +0x00
    unsigned char unknown00C[0x18 - 0x0C];
    float angle;                        // +0x18
    unsigned char unknown01C[0x20 - 0x1C];
    float length;                       // +0x20
    unsigned char unknown024[0x28 - 0x24];
    int field28;                        // +0x28
    int field2C;                        // +0x2C
    unsigned char unknown030[0x354 - 0x30];
};

// Spawn view of the beam laser (vtable 0x004A2D54 slot 3).
struct LaserBeamSpawn
{
    virtual int Spawn(const LaserBeamParams *input);   // 0x00432030

    unsigned char unknown004[0x0C - 4];
    int state;                          // +0x0C
    int type;                           // +0x10
    unsigned char unknown014[0x50 - 0x14];
    ZunVec3 position;                   // +0x50
    unsigned char unknown05C[0x68 - 0x5C];
    float angle;                        // +0x68
    float length;                       // +0x6C
    float widthScale;                   // +0x70
    unsigned char unknown074[0x80 - 0x74];
    int field80;                        // +0x80
    unsigned char unknown084[0x5BC - 0x84];
    int field5BC;                       // +0x5BC
    LaserBeamParams params;             // +0x5C0
    AnmVm body;                         // +0x914
    float scroll;                       // +0xDFC
    float lengths[64][8];               // +0xE00, per strip vertex
};
}
