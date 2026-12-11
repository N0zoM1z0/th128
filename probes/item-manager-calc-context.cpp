#include "../src/ItemLaserHelpers.hpp"
#include "../src/Chain.hpp"
#include "../src/OpusWave02.hpp"

namespace {
int __fastcall ItemCalcCallback(void *manager) {
    return static_cast<IlItemMgr *>(manager)->CalcHook();
}
}

extern "C" int __stdcall ItemManagerCalcProbe(IlItemMgr *manager, ChainElem *entry,
    th128::Ow2Gauge *gauge) {
    entry->SetCallback(ItemCalcCallback);
    entry->arg = manager;
    return gauge->GetRank();
}
