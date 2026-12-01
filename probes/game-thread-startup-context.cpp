#include "../src/GameThreadStartup.hpp"
#include "../src/UpdateTimer.hpp"

extern "C" int __stdcall GameThreadStartupProbe(
    th128::LoadingScreenState *loading, unsigned int id, int interrupt, int priority) {
    int result = th128::GameThreadStartupEntry();
    loading->Finish();
    AnmId vm = { id };
    g_AnmManager->StopVmById(vm, (short)interrupt);
    SetUpdateTimerCurrent(&th128::g_FrameThread->timer, priority);
    g_Chain->CreateAndRegisterCalc(th128::GameThreadFrameCallback, th128::g_FrameThread, priority);
    return result;
}
