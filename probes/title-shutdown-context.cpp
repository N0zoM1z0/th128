#include "mother-shutdown-context.cpp"
#include "../src/TitleShutdown.hpp"

extern "C" int __stdcall TitleShutdownProbe(th128::TitleInf *a, th128::TitleInf *b,
    th128::MotherLifecycle *m0, th128::MotherLifecycle *m1,
    ChainElem *elem, unsigned int slot, AnmManager *manager, ThreadInf *thread) {
    int result = MotherShutdownProbe(m0, m1, elem, slot, manager, thread);
    a->~TitleInf();
    b->~TitleInf();
    AnmId id = { slot };
    manager->StopVmById(id, (short)slot);
    return result;
}
