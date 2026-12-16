// Non-runnable VC10 context for Card Start's real ANM providers.
#include "AnmManager.hpp"
#include "AnmResource.hpp"
#include "Supervisor.hpp"

Supervisor g_Supervisor;
AnmManager *g_AnmManager;
struct AnmPauseStateView;
AnmPauseStateView *g_AnmPauseState;

// Keep the general resource factory ABI without taking the address of the
// manager pointer slot; the game uses that slot through reads and writes.
extern "C" void __stdcall CardStartAnmCreateProbe(AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags, AnmId *id)
{
    *id = resource->CreateVmByScript(script, position, state, flags);
}
