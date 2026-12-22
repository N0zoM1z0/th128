// The HUD reset runs from the debug menu and the game-thread frame.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"

namespace th128 { void ResetStageGui(); }

extern "C" unsigned int __stdcall GuiStageResetProbe(int count, AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags)
{
    // Keep the arguments of the shared VM factory live.
    const AnmId id = resource->CreateVmByScript(script, position, state, flags);
    for (int i = 0; i < count; ++i)
        th128::ResetStageGui();
    return id.id;
}
