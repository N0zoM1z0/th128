#include "ItemLaserHelpers.hpp"

// CbdReg428360 takes both addresses and registers them with its item pool.
// Like the enemy manager's callback, the gates read the live flag word.
int __fastcall CbdCb429360(void *arg) {
    IlGameThread *game = g_IlGameThread;
    if (game != NULL) {
        if (((game->flags60 >> 2) | game->flags60) & 1)
            return 1;
        if (game->flags60 & 0x400)
            return 1;
    }
    return IlItemMgrCalc(static_cast<IlItemMgr *>(arg));
}

int __fastcall CbdCb4293a0(void *arg) {
    return static_cast<IlItemMgr *>(arg)->DrawHook();
}
