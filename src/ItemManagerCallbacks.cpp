#include "ItemLaserHelpers.hpp"

// CbdReg428360 takes both addresses and registers them with its item pool.
int __fastcall CbdCb429360(void *arg) {
    return static_cast<IlItemMgr *>(arg)->CalcHook();
}

int __fastcall CbdCb4293a0(void *arg) {
    return static_cast<IlItemMgr *>(arg)->DrawHook();
}
