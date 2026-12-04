#include "EffectBitmapHelpers.hpp"
#include "GuiDialogTick.hpp"
#include "MenuAnmResource.hpp"
#include "SupervisorPauseHelpers.hpp"

extern "C" int __stdcall DialogueResultProbe(th128::GuiDialogScriptState *, ZunTimer *,
    th128::MenuAnmResource *, AnmId *, int, int, const char *, SpCaptureMgr *, const int *);

extern "C" int __stdcall StageRouteProbe(th128::GuiDialogScriptState *dialog,
    ZunTimer *timer, th128::MenuAnmResource *resource, AnmId *id, int script,
    int mode, const char *path, SpCaptureMgr *capture, const int *rect,
    EffMode558 *effect, int action)
{
    const int result = DialogueResultProbe(dialog, timer, resource, id, script, mode, path, capture, rect);
    effect->SetMode558(action);
    return result;
}
