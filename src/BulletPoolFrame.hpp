#pragma once

#include "BulletFrame.hpp"
#include "Chain.hpp"

namespace th128 {
struct BulletPoolFrame {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
    BulletFrameOwner *cursor;
    BulletFrameOwner *heads[6], *tails[6];
    unsigned char unknown044[0x18];
    int activeCount;
    unsigned int unknown060;
    BulletFrameOwner entries[2001];
    AnmResource *resource;

    int Update();
    int Draw();
};
typedef char BulletPoolHeadsOffset[(offsetof(BulletPoolFrame, heads) == 0x14) ? 1 : -1];
typedef char BulletPoolTailsOffset[(offsetof(BulletPoolFrame, tails) == 0x2C) ? 1 : -1];
typedef char BulletPoolCountOffset[(offsetof(BulletPoolFrame, activeCount) == 0x5C) ? 1 : -1];
typedef char BulletPoolEntriesOffset[(offsetof(BulletPoolFrame, entries) == 0x64) ? 1 : -1];
typedef char BulletPoolFrameSize[(sizeof(BulletPoolFrame) == 0x8A7FA0) ? 1 : -1];
int __fastcall Ow22BulletCalc(void *arg);
int __fastcall Ow22BulletDraw(void *arg);
}
