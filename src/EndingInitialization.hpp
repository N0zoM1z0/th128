#pragma once
#include "Chain.hpp"
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "ZunTimer.hpp"
#include "ThreadInf.hpp"
namespace th128 {
// Physical TH128 views. Original class and translation-unit identity are unknown.
struct EndingScriptState {
    int unknown00;
    ZunTimer timer, timer2, timer3;
    AnmId vms[5];
    const void *cursor;
    unsigned char unknown58[0x74 - 0x58];
    unsigned int flags;
    int unknown78;
    unsigned int color;
    unsigned char unknown80[0xD0 - 0x80];
    ThreadInf thread;
    int unknownEC;
    EndingScriptState(const void *script);
};
struct EndingOwner {
    unsigned int flags, unknown04;
    ChainElem *calc, *draw;
    int unknown10;
    unsigned char *file;
    EndingScriptState *state;
    int ending;
    unsigned int completionFlags;
    int frameCount;
    int Calc();
};
struct EndingGuiView {
    unsigned char unknown00000[0x1C894];
    AnmResource *resource;
    int unknown1C898;
    AnmId vm;
};
struct EndingProgressView {
    unsigned char unknown0000[0x337E];
    unsigned char cleared[6];
};
extern AnmResource *g_EndingAnmResource;
extern EndingGuiView *g_EndingGui;
extern EndingProgressView *g_EndingProgress;
extern int g_EndingKind, g_EndingMode;
extern const char *g_EndingScriptPaths[6];
extern char g_EndingPath[260];
extern unsigned int g_EndingSupervisorFlags, g_EndingInput;
extern int g_EndingNextScene;
int __stdcall AdvanceEndingScript(EndingScriptState *state);
int TickEndingState(EndingScriptState *state);
int __stdcall InitializeEndingOwner(EndingOwner *owner);
int __fastcall EndingCalcCallback(void *owner);
int __fastcall EndingDrawCallback(void *owner);
typedef char EndingOwnerSize[(sizeof(EndingOwner) == 0x28) ? 1 : -1];
typedef char EndingStateSize[(sizeof(EndingScriptState) == 0xF0) ? 1 : -1];
typedef char EndingStateThread[(offsetof(EndingScriptState, thread) == 0xD0) ? 1 : -1];
typedef char EndingStateFlags[(offsetof(EndingScriptState, flags) == 0x74) ? 1 : -1];
}
