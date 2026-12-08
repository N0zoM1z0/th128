#pragma once
#include "AnmVm.hpp"
#include "AnmResource.hpp"

namespace th128 {
// Item entry view (0xA40 bytes): the entry's VM at +0, state at +0xA18 and
// item type at +0xA1C.
struct ItemVmEntry
{
    unsigned char vmHead[0x4D0];                // +0x000, the entry's AnmVm
    unsigned char vmFontWidth;                  // +0x4D0
    unsigned char vmFontHeight;                 // +0x4D1
    unsigned char vmTail[0x4E8 - 0x4D2];
    unsigned char unknown4E8[0xA18 - 0x4E8];
    int state;                                  // +0xA18
    int type;                                   // +0xA1C
    unsigned char unknownA20[0xA40 - 0xA20];

    AnmVm *Vm() { return reinterpret_cast<AnmVm *>(this); }
    int RebindVm();                             // 0x00429720
};

struct ItemVmBulletPool
{
    unsigned char unknown000[0x8A7F9C];
    AnmResource *resource;                      // +0x8A7F9C (bullet.anm)
};
extern ItemVmBulletPool *g_ItemVmBulletPool;    // 0x004B8930
}
