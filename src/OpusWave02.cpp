#include "OpusWave02.hpp"
#include "ReplayInitBatch.hpp"

namespace th128 {

int __stdcall Ow2StampReplayStage(int cleared) {
    Ow2ReplayManager *mgr = g_Ow2ReplayManager;
    _time64(&mgr->stage->date);
    mgr->stage->score = g_RibGameState.score;
    mgr->stage->slowRate = (float)(100.0 - g_Ow2FrameStats->GetSlowRatio() * 100.0);
    mgr->stage->resultValue = cleared != 0 ? mgr->stage->stageValue + 17 : g_RibGameState.stageNum;
    return 0;
}

int __stdcall Ow2RectsOverlap(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2) {
    if (!(x1 - w1 * 0.5 > x2 + w2 * 0.5) && !(x1 + w1 * 0.5 < x2 - w2 * 0.5) &&
        !(y1 - h1 * 0.5 > y2 + h2 * 0.5) && !(y1 + h1 * 0.5 < y2 - h2 * 0.5)) {
        return 1;
    }
    return 0;
}

int Ow2Gauge::GetRank() {
    int i;
    for (i = 0; i < 15; i++) {
        if (value < (float)g_Ow2RankThresholds[g_Ow2RankMode != 0][i]) {
            break;
        }
    }
    return i;
}

int Ow2Enemy::CancelNearbyBullets() {
    Ow2Bullet *bullet = g_Ow2BulletManager->bullets;
    for (int i = 0; i < 2000; i++, bullet++) {
        if ((bullet->flags & 1) && bullet->state == 1 && bullet->type != 0x19) {
            float distSq = (posX - bullet->posX) * (posX - bullet->posX) + (posY - bullet->posY) * (posY - bullet->posY);
            if (distSq < 9216.0f) {
                Ow2CancelBullet(bullet);
            }
        }
    }
    accum += step;
    return 0;
}

} // namespace th128
