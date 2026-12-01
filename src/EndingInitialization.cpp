#include "EndingInitialization.hpp"
#include "GameErrorContext.hpp"
#include "FileSystem.hpp"
#include <string.h>
namespace th128 {
int __fastcall EndingDrawCallback(void *) { return 1; }
int __fastcall EndingCalcCallback(void *context) {
    if (g_EndingMode > 0) {
        g_EndingNextScene = (g_EndingSupervisorFlags & 0x2000) ? 2 : 16;
        return 1;
    }
    return static_cast<EndingOwner *>(context)->Calc();
}
int EndingOwner::Calc() {
    EndingScriptState *script = state;
    if (AdvanceEndingScript(script) != 0) {
        g_EndingNextScene = (g_EndingSupervisorFlags & 0x2000) ? 2 : 16;
        return 1;
    }
    script->timer.Increment();
    ++frameCount;
    unsigned int flags = state->flags;
    if (!(flags & 4) && !(completionFlags & 2) && (flags & 2) && (g_EndingInput & 0x200)) {
        if (frameCount % 12 != 0) return 6;
    }
    return 1;
}
int __stdcall InitializeEndingOwner(EndingOwner *owner) {
    ChainElem *calc = new ChainElem();
    calc->flags |= 3;
    calc->SetCallback(EndingCalcCallback);
    calc->arg = owner;
    g_Chain->RegisterCalc(calc, 32);
    owner->calc = calc;
    ChainElem *draw = new ChainElem();
    draw->flags |= 3;
    draw->SetCallback(EndingDrawCallback);
    draw->arg = owner;
    g_Chain->RegisterDraw(draw, 59);
    owner->draw = draw;
    ZunVec3 position = { 480.0f, 392.0f, 0.0f };
    AnmId &guiVm = g_EndingGui->vm;
    if (guiVm.id == 0) {
        AnmId created = g_EndingGui->resource->CreateVm(&position, 22, 23, 0);
        guiVm = created;
    }
    unsigned char &cleared = g_EndingProgress->cleared[g_EndingKind];
    owner->ending = g_EndingKind;
    if (cleared == 0)
        owner->completionFlags |= 1;
    cleared |= 1;
    if (g_EndingMode == 0)
        g_EndingProgress->cleared[owner->ending] |= 0x10;
    g_EndingPath[0] = '\0';
    strcat(g_EndingPath, g_EndingScriptPaths[owner->ending]);
    owner->file = FileSystem::OpenPath(g_EndingPath, 0, 0);
    if (owner->file == 0) {
        g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    owner->state = new EndingScriptState(owner->file + *reinterpret_cast<unsigned int *>(owner->file + 4));
    return 0;
}
}
