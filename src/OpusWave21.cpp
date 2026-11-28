#include "OpusWave21.hpp"

namespace th128 {

namespace {
inline void Ow21ResetTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

void Ow21PauseMenu::LeaveTo15() {
    if (g_Ow21Gameplay->isReplay == 0) {
        g_Ow21ResumeTime = Ow21GetElapsedSeconds();
    }
    state = 0x15;
    Ow21ResetTimer(stateTimer);
    g_AnmManager->StopVmById(menuVm, 1);
    g_AnmManager->StopVmById(cursorVm, 1);
    g_Ow21TimeScale = savedTimeScale;
}

void Ow21PauseMenu::LeaveTo1C() {
    if (g_Ow21Gameplay->isReplay == 0) {
        g_Ow21ResumeTime = Ow21GetElapsedSeconds();
    }
    state = 0x1C;
    Ow21ResetTimer(stateTimer);
    g_AnmManager->StopVmById(menuVm, 1);
    g_AnmManager->StopVmById(cursorVm, 1);
    g_Ow21TimeScale = savedTimeScale;
}

} // namespace th128
