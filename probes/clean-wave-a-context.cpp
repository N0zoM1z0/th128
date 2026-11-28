#include "../src/CleanWaveA.hpp"
#include <windows.h>

namespace th128 {

float g_CwaGameSpeed;
CwaGameGlobals *g_CwaGameGlobals;
CwaPopupMgr *g_CwaPopupMgr;
CwaBgMgr *g_CwaBgMgr;
CwaAnmMgr *g_CwaAnmMgr;
volatile int g_CwaSink;

__declspec(noinline) void CwaAnmVm::Update() {
    volatile double d = (double)this->alive + 0.5;
    this->alive ^= 1;
    g_CwaSink += this->alive + (int)d;
    Sleep(1);
}

} // namespace th128

extern "C" int __stdcall CleanWaveAProbe(
    void *p0, void *p1, int a, int b) {
    th128::g_CwaGameGlobals = (th128::CwaGameGlobals *)p0;
    void (__stdcall *decFn)(int *, int *) = &th128::CwaDecodeFreeze;
    void (th128::CwaAnmVm::*updFn)() = &th128::CwaAnmVm::Update;
    (((th128::CwaAnmVm *)p0)->*updFn)();

    int w = 0, f = 0;
    decFn(&w, &f);
    th128::CwaDecodeFreeze(&f, &w);

    th128::CwaUpdateStripVertices((th128::CwaStripMesh *)p0);
    th128::CwaUpdateStripVertices((th128::CwaStripMesh *)p1);

    th128::CwaSpawnPopupNumber((const th128::CwaVec3 *)p0, a, b);
    th128::CwaSpawnPopupNumber((const th128::CwaVec3 *)p1, b, a);

    int r = th128::CwaBulletStartCancel((th128::CwaBullet *)p0);
    r += th128::CwaBulletStartCancel((th128::CwaBullet *)p1);

    th128::CwaBgJumpToLabel(a);
    th128::CwaBgJumpToLabel(b);

    th128::CwaCleanupEnemies((th128::CwaEnemyMgr *)p0);
    th128::CwaCleanupEnemies((th128::CwaEnemyMgr *)p1);

    r += th128::CwaStageUpdateBg((th128::CwaStage *)p0);
    r += th128::CwaStageUpdateBg((th128::CwaStage *)p1);

    th128::CwaBroadcastInterrupt((th128::CwaAnmVm *)p0, (unsigned int)a, (short)b);
    th128::CwaBroadcastInterrupt((th128::CwaAnmVm *)p1, (unsigned int)b, (short)a);

    return w + f + r + th128::g_CwaSink;
}
