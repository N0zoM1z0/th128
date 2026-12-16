#include "../src/EnemyExtension.hpp"

// Keep the established dynamic factory caller live as well as the five
// original call sites below, so LTCG retains the target factory ABI.
#pragma comment(linker, "/include:_GuiVmActionsProbe@36")
#pragma comment(linker, "/include:_ScreenEffectFactoryProbe@16")

namespace th128 {
struct EndingScriptState;
struct FrameThreadState;
struct TitleFrameView;
int __stdcall AdvanceEndingScript(EndingScriptState *state);
int __stdcall RunGameThreadFrame(FrameThreadState *state);
int UpdateTitleMode8(TitleFrameView *owner);
int __stdcall UpdateTitleMode11(TitleFrameView *owner);
}

// Root the five original direct screen-effect paths in one linked image.
extern "C" int __stdcall EnemyExtensionScreenProbe(void *owner, int path)
{
    switch (path)
    {
    case 1: return th128::AdvanceEndingScript(static_cast<th128::EndingScriptState *>(owner));
    case 2: return th128::RunGameThreadFrame(static_cast<th128::FrameThreadState *>(owner));
    case 3: return th128::UpdateTitleMode8(static_cast<th128::TitleFrameView *>(owner));
    case 4: return th128::UpdateTitleMode11(static_cast<th128::TitleFrameView *>(owner));
    default: return static_cast<th128::EnemyExtensionActor *>(owner)->th128::EnemyExtensionActor::OnSubHook();
    }
}
