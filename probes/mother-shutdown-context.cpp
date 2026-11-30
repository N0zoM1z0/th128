#include "../src/MotherShutdown.hpp"
#include "../src/AnmManager.hpp"
#include "../src/Supervisor.hpp"

Supervisor g_Supervisor;
Chain *g_Chain = 0;
AnmManager *g_AnmManager = 0;
int g_ThreadFlag4B4D8C = 0;

extern "C" int __stdcall MotherShutdownProbe(th128::MotherLifecycle *a, th128::MotherLifecycle *b,
    ChainElem *elem, unsigned int slot, AnmManager *manager, ThreadInf *thread) {
    a->~MotherLifecycle();
    b->~MotherLifecycle();
    g_Chain->Cut(elem);
    manager->ReleaseAnm(slot);
    thread->Stop();
    return 0;
}
