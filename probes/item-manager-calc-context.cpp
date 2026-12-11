#include "../src/ItemLaserHelpers.hpp"
#include "../src/Chain.hpp"

namespace {
int __fastcall ItemCalcCallback(void *manager) {
    return static_cast<IlItemMgr *>(manager)->CalcHook();
}
}

extern "C" void __stdcall ItemManagerCalcProbe(IlItemMgr *manager, ChainElem *entry) {
    entry->SetCallback(ItemCalcCallback);
    entry->arg = manager;
}
