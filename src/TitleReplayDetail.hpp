#pragma once

#include <stddef.h>

namespace th128 {

struct TitleReplayDetailSlot;

// Draw view of the title state at 0x0044BDB0.
struct TitleReplayDetail {
    unsigned char pad00[0x24];
    int state;
    int cursor;
    unsigned char pad2c[0x1d8 - 0x2c];
    int page;
    unsigned char pad1dc[0x2b8 - 0x1dc];
    int slideTimer;
    float slideTimerF;
    unsigned char pad2c0[0x5a2c - 0x2c0];
    int selectedSlot;
    int pad5a30;
    TitleReplayDetailSlot *slots[100];

    int Draw();
};

static_assert(offsetof(TitleReplayDetail, page) == 0x1D8, "replay page offset");
static_assert(offsetof(TitleReplayDetail, slideTimer) == 0x2B8, "replay slide timer offset");
static_assert(offsetof(TitleReplayDetail, selectedSlot) == 0x5A2C, "selected replay offset");
static_assert(offsetof(TitleReplayDetail, slots) == 0x5A34, "replay slot array offset");

} // namespace th128
