#include "ItemWave1.hpp"
#include "CardActivityViews.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include "MotionPopupHelpers.hpp"
#include "PlayerStageReset.hpp"
#include "SoundManager.hpp"

namespace th128 {

static_assert(offsetof(Iw1Item, pos) == 0x9d4 && sizeof(Iw1Item) == 0xa40,
    "item pickup layout");

static inline void CutChainLocked(void *elem) {
    Iw1ChainManager *mgr = g_Iw1ChainManager;
    if (elem != 0) {
        if ((g_Iw1SupervisorFlags & 0x8000u) != 0) {
            EnterCriticalSection(&g_Iw1ChainCritSec);
            ++g_Iw1ChainCritSecDepth;
        }
        mgr->Cut(elem);
        if ((g_Iw1SupervisorFlags & 0x8000u) != 0) {
            LeaveCriticalSection(&g_Iw1ChainCritSec);
            --g_Iw1ChainCritSecDepth;
        }
    }
}

int GetFreezeLevel(const Iw1Globals *g) {
    int tableIdx = (g_Iw1Globals.modeFlag != 0) ? 1 : 0;
    for (int i = 0; i < 15; ++i) {
        if (g->freezeRate < (float)g_Iw1FreezeThresholds[tableIdx][i]) {
            return i;
        }
    }
    return 15;
}

void __stdcall AddMotivation(int delta) {
    int prev = g_Iw1Globals.motivation;
    if (g_Iw1Globals.gameOverFlag != 0) {
        return;
    }
    int next = prev + delta;
    g_Iw1Globals.motivation = next;
    if (next / 10000 > prev / 10000) {
        PlaySfx(0x12);
        g_Iw1Gui->ShowPopup(4, 4, 0);
    }
    if (g_Iw1Globals.motivation > 100000) {
        g_Iw1Globals.motivation = 100000;
    } else if (g_Iw1Globals.motivation < 0) {
        g_Iw1Globals.gameOverFlag = 1;
    }
}

void __stdcall AddPerfectFreeze(int delta) {
    int prev = g_Iw1Globals.perfectFreeze;
    int next = prev + delta;
    g_Iw1Globals.perfectFreeze = next;
    if (next > 30000) {
        next = 30000;
        g_Iw1Globals.perfectFreeze = next;
    }
    if (next / 10000 > prev / 10000) {
        PlaySfx(0x48);
        g_Iw1Gui->ShowPopup(2, 2, 0);
        g_Iw1Gui->UpdateMeterAnms();
    } else if (next < 0) {
        g_Iw1Globals.perfectFreeze = 0;
    }
}

int Iw1HelpInf::Initialize(Iw1HelpInf *self) {
    Iw1ChainElem *c = new Iw1ChainElem();
    c->flags = (c->flags & ~2u) | 1u;
    c->callback = (void *)&HelpCalcCb;
    c->onRegister = 0;
    c->onCut = 0;
    c->arg = self;
    RegisterCalcChain(c, 0x0a);
    self->calcChain = c;

    Iw1ChainElem *d = new Iw1ChainElem();
    d->flags = (d->flags & ~2u) | 1u;
    d->callback = (void *)&HelpDrawCb;
    d->onRegister = 0;
    d->onCut = 0;
    d->arg = self;
    RegisterDrawChain(d, 0x40);
    self->drawChain = d;

    StartLoaderThread(&HelpLoaderEntry);
    self->timer.Reset();
    self->state = 0;
    return 0;
}

Iw1ItemManager::~Iw1ItemManager() {
    CutChainLocked(this->calcChain);
    CutChainLocked(this->drawChain);
    g_Iw1ItemManager = 0;
}

static __forceinline int AddOneItemPower() {
    const int limit = g_PlayerOptionGame.rankThreshold74;
    int power = g_PlayerOptionGame.power;
    if (power >= limit)
        return 0;

    ++power;
    g_PlayerOptionGame.power = power;
    if (power > limit) {
        power = limit;
        g_PlayerOptionGame.power = power;
    }
    const int step = g_PlayerOptionGame.powerDivisor78;
    return (power - 1) / step != power / step;
}

// The kind-1 collection arm at 0x00429120.
void Iw1Item::CollectPoint() {
    const int level = g_PlayerOptionGauge.GetRank();
    const int limit = g_PlayerOptionGame.rankThreshold74;
    if (level >= limit) {
        ++g_Score;
        if (g_Score >= 1000000000)
            g_Score = 999999999;
        ShowNumericPopup(&pos, 100, -1);
        return;
    }
    if (AddOneItemPower()) {
        g_PlayerStageReset->RebuildOptions();
        ShowNumericPopup(&pos, -1, -192);
        g_SoundManager.PlaySfxWithPan(13, pos.x);
        g_Em4B4D30 += 12;
        if (g_Em4B4D30 > 1024)
            g_Em4B4D30 = 1024;
        else if (g_Em4B4D30 < -1024)
            g_Em4B4D30 = -1024;
    }
}

} // namespace th128
