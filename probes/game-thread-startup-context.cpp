#include "../src/GameThreadStartup.hpp"
#include "../src/UpdateTimer.hpp"
#include "../src/PlayerStageReset.hpp"

extern "C" int __stdcall GameThreadStartupProbe(
    th128::LoadingScreenState *loading, unsigned int id, int interrupt, int priority,
    ChainCallback callback, th128::PlayerStageResetState *player) {
    int result = th128::GameThreadStartupEntry();
    loading->Finish();
    AnmId vm = { id };
    g_AnmManager->StopVmById(vm, (short)interrupt);
    SetUpdateTimerCurrent(&th128::g_FrameThread->timer, priority);
    // Other chain registrants supply independent callbacks and priorities.
    g_Chain->CreateAndRegisterCalc(callback, th128::g_FrameThread, priority);
    g_Chain->CreateAndRegisterDraw(callback, th128::g_FrameThread, priority);
    player->RebuildOptions();
    return result;
}
