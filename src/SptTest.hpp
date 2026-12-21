#pragma once

#include <stddef.h>
#include "MenuCursor.hpp"
#include "ThreadInf.hpp"

class SptInf;
class SptResourceInf;

namespace th128 {
// The existing chain adapter calls this Spt Test view under a legacy name.
struct ScoreRecordView {
    unsigned char unknown00[0x10];
    ThreadInf worker;
    unsigned int unknown02C;
    int state;
    char **files;
    int fileCount;
    MenuCursor tab;
    MenuCursor file;
    MenuCursor sub;
    float positionX;
    float positionY;
    float positionZ;
    int timer;
    unsigned int flags;
    SptResourceInf *resource;
    SptInf *vm;

    int Update();
};
static_assert(offsetof(ScoreRecordView, state) == 0x30, "Spt Test state");
static_assert(offsetof(ScoreRecordView, file) == 0x114, "Spt Test file cursor");
static_assert(offsetof(ScoreRecordView, sub) == 0x1ec, "Spt Test sub cursor");
static_assert(offsetof(ScoreRecordView, vm) == 0x2dc, "Spt Test VM");
}
