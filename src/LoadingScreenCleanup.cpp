#include "LoadingScreenCleanup.hpp"

namespace th128 {

void LoadingScreenState::Finish() {
    if (state == 1) {
        g_AnmManager->StopVmById(g_LoadingScreenVmA, 1);
        g_AnmManager->StopVmById(g_LoadingScreenVmB, 1);
        g_AnmManager->StopVmById(g_LoadingScreenVmC, 1);
        g_LoadingScreenVmA.id = 0;
        g_LoadingScreenVmB.id = 0;
        g_LoadingScreenVmC.id = 0;
        state = 0;
    }
    if (g_LoadingScreenVisible != 0)
        g_LoadingScreenVisible = 0;
}

} // namespace th128
