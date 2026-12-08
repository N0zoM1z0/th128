#pragma once
#include "AnmHelpers.hpp"

namespace th128 {
// Owner of a single VM id at +0x68 (the object beside the FPS counter code);
// 0x0041FBA0 deletes that VM.
struct VmIdOwner68
{
    unsigned char unknown000[0x68];
    AnmId vm;                           // +0x68
    void DeleteVm();
};

// Freeze/card owner at 0x004B8934: flag word +0x7C, VM id +0x20.
struct FreezeVmOwner
{
    unsigned char unknown000[0x20];
    AnmId vm;                           // +0x20
    unsigned char unknown024[0x7C - 0x24];
    unsigned int flags;                 // +0x7C
};
extern FreezeVmOwner *g_FreezeVmOwner;  // 0x004B8934

void EndFreezeVm();                     // 0x00414E80
}
