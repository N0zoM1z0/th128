#include "GuiDialogTick.hpp"
#include "MenuAnmResource.hpp"
#include "OpusWave08.hpp"
#include "SupervisorPauseHelpers.hpp"

extern "C" int __stdcall GuiDialogTickProbe(th128::GuiDialogScriptState *, ZunTimer *);

// Keep the ordinary menu, BGM and capture APIs live with varying arguments.
// The result-screen path is reached through the actual dialogue dispatcher.
extern "C" int __stdcall DialogueResultProbe(th128::GuiDialogScriptState *dialog,
    ZunTimer *timer, th128::MenuAnmResource *menuResource, AnmId *id, int script,
    int bgmMode, const char *path, SpCaptureMgr *captures, const int *rect)
{
    const int dialogue = GuiDialogTickProbe(dialog, timer);
    *id = menuResource->CreateMenuVm(script);
    const int bgm = th128::Ow8PlayBgmFile(bgmMode, path);
    const int capture = captures->AllocSlot(rect[0], rect[1], rect[2], rect[3], rect[4], rect[5]);
    return dialogue + bgm + capture;
}
