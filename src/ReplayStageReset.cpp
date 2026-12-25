#include "GameThreadFrame.hpp"
#include "ReplayInitBatch.hpp"
#include "CleanBatchB.hpp"
#include "PlayerReplayHelpers.hpp"
#include "OpusWave02.hpp"
#include "Supervisor.hpp"

namespace th128 {
namespace {
struct ReplayPlayerFocusView {
    unsigned char pad0[0x43a88];
    int focused43a88;
};
// 0x004D33CC lies inside the supervisor object at 0x004D2E60.
struct SupervisorReplayFlag {
    unsigned char unknown000[0x56C];
    int value;                                  // +0x56C
};
}

void PrepareFrameReplay() {
    RibReplayMgr *mgr = g_RibReplayMgr;
    if (mgr->calcElem0 != 0)
        mgr->calcElem0->flags |= 2;
    if (mgr->calcElem1 != 0)
        mgr->calcElem1->flags |= 2;
    if (mgr->drawElem != 0)
        mgr->drawElem->flags |= 2;

    if (mgr->mode == 0) {
        RibStageHeader *stage = mgr->stageHeaders[g_RibGameState.stageNum];
        reinterpret_cast<PrReplayList *>(mgr)->FreeStageChunks(g_RibGameState.stageNum);
        mgr->curBlockNode = reinterpret_cast<CbbReplayMgr *>(mgr)->AllocStageBlock(g_RibGameState.stageNum);
        if (reinterpret_cast<SupervisorReplayFlag &>(g_Supervisor).value == 0) {
            stage->score = g_RibGameState.score;
            stage->field10 = (short)reinterpret_cast<Ow2Gauge *>(&g_RibGameState)->GetRank();
            stage->field14 = g_RibGameState.field1c;
            stage->field20 = g_RibGameState.field68;
            stage->field28 = g_RibGameState.field80;
            stage->field80 = g_RibGameState.fieldA4;
            stage->field84 = g_RibGameState.fieldB0;
            stage->field88 = g_RibGameState.floatA0;
        }
        stage->field18 = g_PrPlayer->fixedPosED8.x;
        stage->field1c = g_PrPlayer->fixedPosED8.y;
        mgr->curStage = g_RibGameState.stageNum;
        mgr->field3a4 = 0;
        mgr->stageHeaders[mgr->curStage]->pad24 =
            reinterpret_cast<ReplayPlayerFocusView *>(g_PrPlayer)->focused43a88;
    } else if (mgr->mode == 1) {
        RibStageHeader *stage = mgr->slots[g_RibGameState.stageNum].stageHeader;
        mgr->curStage = g_RibGameState.stageNum;
        PrPlayerExact::SetFixedPos(reinterpret_cast<const PrIVec2 *>(&stage->field18));
        reinterpret_cast<ReplayPlayerFocusView *>(g_PrPlayer)->focused43a88 = stage->pad24;
        if (g_RibGameState.stageNum == 3)
            mgr->pad14 = 1;
        RibPlaybackSlot *slot = &mgr->slots[g_RibGameState.stageNum];
        slot->curA = slot->bufA;
        slot->curB = slot->bufB;
        slot->state = 0;
    }
    mgr->field3a4 = 0;
}
}
