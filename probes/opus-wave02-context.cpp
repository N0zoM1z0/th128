#include "../src/OpusWave02.hpp"
#include <windows.h>

namespace th128 {
extern volatile int g_Ow2Sink;
__declspec(noinline) void Ow2ResetVm(void *vm) {
    g_Ow2Sink += *(int *)vm;
    Sleep(1);
    g_Ow2Sink += *(int *)vm;
}
__declspec(noinline) void Ow2CancelBullet(Ow2Bullet *bullet) {
    bullet->type = 0x19;
    Ow2ResetVm(&bullet->pad0004[4]);
    bullet->flags |= 0x10;
}
}

extern void *g_Ow2Escape;

extern "C" int __stdcall OpusWave02Probe(int a, float *f) {
    int (th128::Ow2Enemy::*cancel)() = &th128::Ow2Enemy::CancelNearbyBullets;
    g_Ow2Escape = *(void **)&cancel;
    int r = th128::Ow2StampReplayStage(a);
    r += th128::Ow2StampReplayStage(a + 1);
    r += th128::Ow2RectsOverlap(f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
    r += th128::Ow2RectsOverlap(f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[0]);
    r += ((th128::Ow2Gauge *)f)->GetRank();
    r += ((th128::Ow2Gauge *)(f + a))->GetRank();
    r += ((th128::Ow2Enemy *)f)->CancelNearbyBullets();
    r += ((th128::Ow2Enemy *)(f + a))->CancelNearbyBullets();
    return r;
}
