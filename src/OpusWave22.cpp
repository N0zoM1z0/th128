#include "OpusWave22.hpp"

namespace th128 {

int Ow22BulletManager::Initialize() {
    anm = AnmManager::PreloadAnm(6, "bullet.anm");
    if (anm == 0) {
        g_GameErrorContext.Log("\x93\x47\x92\x65\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    nextBullet = bullets;
    *(short *)&bullets[0x8A780E - 0x64] = 6;
    calcElem = g_Chain->CreateAndRegisterCalc(Ow22BulletCalc, this, 0x18);
    drawElem = g_Chain->CreateAndRegisterDraw(Ow22BulletDraw, this, 0x20);
    return 0;
}

int Ow22PreloadFrontAnm() {
    if (AnmManager::PreloadAnm(5, "front.anm") == 0) {
        g_GameErrorContext.Log("\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    return 0;
}

int Ow22PreloadBulletAnm() {
    if (AnmManager::PreloadAnm(6, "bullet.anm") == 0) {
        g_GameErrorContext.Log("\x93\x47\x92\x65\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    return 0;
}

// 0x00432E80: load both shared stage resources, stopping at the first failure.
int Ow22PreloadFrontAndBulletAnm() {
    if (Ow22PreloadFrontAnm() != 0)
        return -1;
    if (Ow22PreloadBulletAnm() != 0)
        return -1;
    return 0;
}

} // namespace th128
