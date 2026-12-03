#pragma once
#include "GuiStageCleanup.hpp"
namespace th128 {
struct BulletTimerRow48 {
    ZunTimer timer;
    unsigned char unknown014[0x34];
};
struct BulletEntryLifecycle {
    unsigned int flags, unknown004;
    GuiVmStorage vmA, vmB;
    unsigned char unknown9D8[0xA2A - 0x9D8];
    unsigned short state;
    unsigned char unknownA2C[0xD5C - 0xA2C];
    BulletTimerRow48 rows[13];
    unsigned char unknown1104[0x1138 - 0x1104];
    ZunTimer timer1138;
    unsigned char unknown114C[0x1164 - 0x114C];
    ZunTimer timer1164;
    unsigned char unknown1178[0x1184 - 0x1178];
    ZunTimer timer1184, timer1198;
    unsigned char unknown11AC[0xC];
    BulletEntryLifecycle();
    ~BulletEntryLifecycle();
};
typedef char BulletTimerRowSize[(sizeof(BulletTimerRow48) == 0x48) ? 1 : -1];
typedef char BulletEntryVmA[(offsetof(BulletEntryLifecycle, vmA) == 8) ? 1 : -1];
typedef char BulletEntryVmB[(offsetof(BulletEntryLifecycle, vmB) == 0x4F0) ? 1 : -1];
typedef char BulletEntryState[(offsetof(BulletEntryLifecycle, state) == 0xA2A) ? 1 : -1];
typedef char BulletEntryRows[(offsetof(BulletEntryLifecycle, rows) == 0xD5C) ? 1 : -1];
typedef char BulletEntryTimerA[(offsetof(BulletEntryLifecycle, timer1138) == 0x1138) ? 1 : -1];
typedef char BulletEntryTimerB[(offsetof(BulletEntryLifecycle, timer1198) == 0x1198) ? 1 : -1];
typedef char BulletEntrySize[(sizeof(BulletEntryLifecycle) == 0x11B8) ? 1 : -1];
}
