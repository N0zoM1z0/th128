#ifndef TH128_SOUND_UPDATE_BATCH_HPP
#define TH128_SOUND_UPDATE_BATCH_HPP

#include <windows.h>

struct SubSupervisor {
    unsigned char pad00[0x1eb];     // +0x000 (0x4d2e60)
    unsigned char bgmEnabled;       // +0x1eb (0x4d304b)
    unsigned char sfxEnabled;       // +0x1ec (0x4d304c)
    unsigned char pad1ed[0x1b];
    unsigned char flags208;         // +0x208 (0x4d3068)
    unsigned char pad209[0x38f];
    unsigned int supFlags;          // +0x598 (0x4d33f8)
    unsigned char pad59c[0x27c];
    CRITICAL_SECTION criticalSections[12]; // +0x818 (0x4d3678)
    unsigned char lockDepths[12];         // +0x938 (0x4d3798)
    unsigned char pad944[0x9cc - 0x944];
};

extern SubSupervisor g_SubSup;              // 0x4d2e60

int SubCheck4580c0();                               // 0x4580c0

#endif
