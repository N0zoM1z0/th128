#pragma once

#include "AnmVm.hpp"

namespace th128 {

struct PlayerStorageVm : AnmVm {
    ~PlayerStorageVm();
};

struct PlayerTimerEntry {
    ZunTimer timer;
    unsigned char fields[0x64];
};

struct PlayerSubItemA {
    PlayerSubItemA();
    unsigned int fields[2];
};

struct PlayerSubItemB {
    PlayerSubItemB();
    unsigned int fields[2];
};

struct PlayerTimerEntryB {
    unsigned char fields00[0x48];
    ZunTimer timer;
    unsigned char fields5C[0x1C];
};

struct PlayerStorageGroup {
    unsigned char fields00[0x10];
    PlayerSubItemA first[7];
    unsigned char fields38[0x10];
    PlayerSubItemB second[7];
    unsigned char fields80[0x1C];
    ZunTimer timer;
    unsigned char fieldsC0[0x24];
};

struct PlayerStorage {
    PlayerStorage();
    unsigned char fields00[0x14];
    PlayerStorageVm vm0, vm1, vm2;
    unsigned char fields0ECC[0xF80 - 0xECC];
    ZunTimer timer0F80, timer0F94;
    PlayerTimerEntry entriesA[0x100];
    unsigned char fields87A8[0x87C0 - 0x87A8];
    PlayerStorageGroup groups[8];
    PlayerTimerEntryB entriesB[0x7D1];
    ZunTimer timer438D8;
    unsigned char fields438EC[0x10];
    ZunTimer timer438FC, timer43910;
    unsigned char fields43924[0x43A94 - 0x43924];
};

extern PlayerStorage *g_PlayerStorage;
typedef char PlayerStorageSize[(sizeof(PlayerStorage) == 0x43A94) ? 1 : -1];
}
