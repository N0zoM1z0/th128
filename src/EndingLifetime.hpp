#pragma once
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "CleanBatchC.hpp"
#include "ThreadInf.hpp"
#include "ZunTimer.hpp"
namespace th128 {
// Physical lifecycle views; original class/TU identities remain unproved.
struct EndingLifetimeState {
    int unknown00;
    ZunTimer timer, timer2, timer3;
    AnmId textVms[5];
    const void *cursor;
    unsigned char unknown58[0xD0 - 0x58];
    ThreadInf thread;
    int unknownEC;
    ~EndingLifetimeState();
};
struct EndingLifetimeOwner {
    unsigned int flags, unknown04;
    CbcChainElem *calc, *draw;
    int unknown10;
    void *file;
    EndingLifetimeState *state;
    int ending;
    unsigned int completionFlags;
    int frameCount;
    ~EndingLifetimeOwner();
};
extern EndingLifetimeOwner *g_EndingLifetimeOwner;
extern CbcChain *g_EndingLifetimeChain;
extern void *g_EndingLifetimeAux;
void DestroyEndingLifetimeOwner();
typedef char EndingLifetimeStateSize[(sizeof(EndingLifetimeState) == 0xF0) ? 1 : -1];
typedef char EndingLifetimeThreadOffset[(offsetof(EndingLifetimeState, thread) == 0xD0) ? 1 : -1];
typedef char EndingLifetimeOwnerSize[(sizeof(EndingLifetimeOwner) == 0x28) ? 1 : -1];
}
