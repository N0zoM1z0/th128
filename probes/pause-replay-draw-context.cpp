// The draw callback is registered by Ow19TimedPair::Register.
#include "../src/AnmManager.hpp"
#include "../src/OpusWave19.hpp"

extern "C" int __stdcall PauseReplayDrawProbe(void *pair, AnmManager *manager, AnmId id)
{
    // Keep the manager argument of the shared VM lookup live.
    AnmVm *const vm = manager->GetVmById(id);
    return th128::Ow19PairDraw(pair) + (vm != 0);
}
