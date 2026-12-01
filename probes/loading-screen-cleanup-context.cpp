#include "../src/LoadingScreenCleanup.hpp"

extern "C" void __stdcall LoadingScreenCleanupProbe(
    th128::LoadingScreenState *state, unsigned int id, int interrupt) {
    state->Finish();
    AnmId vm = { id };
    g_AnmManager->StopVmById(vm, (short)interrupt);
}
