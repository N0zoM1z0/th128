#include "title-shutdown-context.cpp"

extern "C" int __stdcall TitleConstructionProbe(th128::TitleInf *a, th128::TitleInf *b,
    th128::MotherLifecycle *m0, th128::MotherLifecycle *m1,
    ChainElem *elem, unsigned int slot, AnmManager *manager, ThreadInf *thread) {
    int result = TitleShutdownProbe(a, b, m0, m1, elem, slot, manager, thread);
    th128::TitleInf *title = th128::TitleInf::Create();
    delete title;
    return result;
}
