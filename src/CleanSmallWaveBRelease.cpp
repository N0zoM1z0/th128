#include "CleanSmallWaveB.hpp"

#include <new>

namespace th128 {
// 0x0041F950: out-of-line self deletion of the fog manager (no caller remains).
CsbFogMgr *DeleteFogManager(CsbFogMgr *fog)
{
    fog->~CsbFogMgr();
    ::operator delete(fog);
    return fog;
}

// 0x0041F970: delete the global fog manager.
void DestroyFogManager()
{
    CsbFogMgr *fog = g_CsbFogMgr;
    if (fog != 0) {
        fog->~CsbFogMgr();
        ::operator delete(fog);
    }
}
}
