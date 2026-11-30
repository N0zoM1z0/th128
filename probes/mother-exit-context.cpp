#include "mother-shutdown-context.cpp"
#include "../src/MotherExit.hpp"
#include "../src/EndingIceWave.hpp"
#include "../src/ReplayWave1.hpp"
#include "../src/LifecycleWaveB.hpp"

extern "C" int __stdcall MotherExitProbe(th128::MotherLifecycle *a, th128::MotherLifecycle *b,
    ChainElem *elem, unsigned int slot, AnmManager *manager, ThreadInf *thread,
    th128::EiwEnding *ending, th128::Rw1ReplayManager *replay, th128::LwbHelpInf *help) {
    int result = MotherShutdownProbe(a, b, elem, slot, manager, thread);
    th128::ExitMotherScenes();
    ending->~EiwEnding();
    replay->~Rw1ReplayManager();
    help->Shutdown();
    return result;
}
