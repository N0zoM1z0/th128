// The HUD reset runs from the debug menu and the game-thread frame.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/GameThreadFrame.hpp"

extern "C" unsigned int __stdcall GuiStageResetProbe(th128::FrameThreadState *frame, AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags)
{
    // Keep the arguments of the shared VM factory live.
    const AnmId id = resource->CreateVmByScript(script, position, state, flags);
    // The real stage-frame caller enters with an aligned stack.
    th128::RunGameThreadFrame(frame);
    return id.id;
}
