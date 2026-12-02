#include "GameThreadFrame.hpp"
#include "ReplayInitBatch.hpp"
#include "CleanBatchB.hpp"
#include "PlayerReplayHelpers.hpp"
#include "OpusWave02.hpp"

RibReplayMgr *g_RibReplayMgr;
RibGameState g_RibGameState;
unsigned int g_RibFlag4d33cc;
PrPlayerExact *g_PrPlayer;

extern "C" int __stdcall ReplayStageResetProbe(int operation, RibReplayMgr *manager,
    int stage, const PrIVec2 *position, th128::Ow2Gauge *gauge,
    PrPlayerExact *player, const RibGameState *game, unsigned int replayFlag) {
    g_PrPlayer = player;
    if (operation == 0) {
        g_RibReplayMgr = manager;
        g_RibGameState = *game;
        g_RibFlag4d33cc = replayFlag;
        th128::PrepareFrameReplay();
        return 0;
    }
    if (operation == 1) {
        PrPlayerExact::SetFixedPos(position);
        return 0;
    }
    if (operation == 2)
        return (int)reinterpret_cast<CbbReplayMgr *>(manager)->AllocStageBlock(stage);
    if (operation == 3) {
        reinterpret_cast<PrReplayList *>(manager)->FreeStageChunks(stage);
        return 0;
    }
    return gauge->GetRank();
}
