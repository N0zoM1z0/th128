#pragma once
#include "Chain.hpp"
#include "ThreadInf.hpp"
#include "MenuCursor.hpp"
#include "GuiStageCleanup.hpp"
namespace th128 {
struct DebugMenuLifecycle {
    unsigned int flags, unknown004;
    ChainElem *calcElement, *drawElement;
    ThreadInf worker;
    unsigned int unknown02C;
    int state;
    char **files;
    int fileCount;
    MenuCursor column, file, subroutine;
    unsigned int unknown2C4;
    GuiVmStorage vm;
    unsigned char unknown7B0[0x14];
    DebugMenuLifecycle();
    ~DebugMenuLifecycle();
};
typedef char DebugMenuLifecycleWorker[(offsetof(DebugMenuLifecycle, worker) == 0x10) ? 1 : -1];
typedef char DebugMenuLifecycleVm[(offsetof(DebugMenuLifecycle, vm) == 0x2C8) ? 1 : -1];
typedef char DebugMenuLifecycleSize[(sizeof(DebugMenuLifecycle) == 0x7C4) ? 1 : -1];
extern DebugMenuLifecycle *g_DebugMenuLifecycle;
DebugMenuLifecycle *CreateDebugMenuOwner();
void __stdcall ReleaseDebugMenuOwner(DebugMenuLifecycle *owner);
}
