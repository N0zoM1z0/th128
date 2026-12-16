// Real title registration plus one fully runtime CreateVm call, so the shared
// resource method keeps its complete argument list as it does in the game.
#include "../src/AnmManager.hpp"
#include "../src/AnmResource.hpp"
#include "../src/CleanBatchE.hpp"
extern "C" unsigned int __stdcall TitleDifficultyProbe(AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags)
{
    CbeInit445330();
    return resource->CreateVmByScript(script, position, state, flags).id;
}
