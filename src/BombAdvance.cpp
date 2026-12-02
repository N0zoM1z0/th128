#include "BombAdvance.hpp"
#include "BombState.hpp"
#include "BombGridReset.hpp"
#include "CardInf.hpp"
#include "SoundManager.hpp"
#include "LaserMotherHelpers.hpp"
#include "BulletHelpers.hpp"
#include "AnmHelpers.hpp"
#include "AsciiInfCore.hpp"

struct BombAdvancePlayer {
    unsigned char unknown000[0xECC];
    ZunVec3 position;
    unsigned char unknownED8[0x87B0 - 0xED8];
    float speed;
    unsigned char unknown87B4[0x438D8 - 0x87B4];
    ZunTimer protection;
};
extern BombAdvancePlayer *g_BombAdvancePlayer;

static inline void ContinueBombProtection()
{
    ZunTimer &timer = g_BombAdvancePlayer->protection;
    timer.Initialize();
    timer.currentF = 10.0f;
    timer.current = 10;
    timer.previous = 9;
}
static inline void CancelBombCardBonus()
{
    CardInf *card = g_CardInf;
    if (card->flags & 1u)
    {
        if (card->timer.current >= 60)
        {
            card->bonus = 0;
            card->flags &= ~0x46u;
        }
        else if (g_BombState->active != 0)
            card->flags |= 0x40u;
    }
}

int __stdcall AdvanceBombEffect(BombState *state)
{
    ContinueBombProtection();
    if (state->timer14.current >= 180)
    {
        CancelBombCardBonus();
        g_SoundManager.PlaySfx(71);
        ResetBombTrackedObjects();
        return -1;
    }
    if (state->timer14.current == 120)
    {
        LmLaserMgr::CancelAll(1, 0);
        EnemyMgrMini *manager = g_EnemyMgrMini;
        manager->field6B200 = 12000;
        manager->field6B218 = 1;
        CancelBombCardBonus();
        manager->flags6B1FC |= 4;
        AnmHelpers::DeleteVmByIdPtr(&state->effectId);
        StageBgMini *background = static_cast<StageBgMini *>(state->background538);
        if (background != 0)
        {
            background->Cleanup();
            delete background;
        }
        state->background538 = 0;
        g_BombAdvancePlayer->speed = 1.0f;
        g_AnmManager->StopVmById(state->worldId, 1);
        g_SoundManager.PlaySfxWithPan(47, g_BombAdvancePlayer->position.x);
        g_SoundManager.PlaySfx(69);
        g_SoundManager.StopSfx(51);
    }
    else if (state->timer14.current < 120)
    {
        g_BombAdvancePlayer->speed = 0.5f;
        state->position = g_BombAdvancePlayer->position;
    }
    return 0;
}
