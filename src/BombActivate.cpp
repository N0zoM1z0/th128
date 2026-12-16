#include "BombActivate.hpp"
#include "BombState.hpp"
#include "BulletHelpers.hpp"
#include "EnemyDeath.hpp"
#include "GuiCoreWave.hpp"
#include "CardInf.hpp"
#include "SoundManager.hpp"
#include "OpusWave10.hpp"
#include <string.h>

struct BombActorCounterView { unsigned char unknown000[0x14]; int count; };
struct BombGuiResourceView { unsigned char unknown000[0x5A34]; th128::EnemyWorldAnimationResource *resource; };
extern BombActorCounterView *g_BombActorCounter;
extern BombGuiResourceView *g_BombGuiResources;

static inline void SetBombProtection(int value)
{
    ZunTimer &timer = th128::g_EnemyFramePlayer->protectionTimer;
    timer.Initialize();
    timer.currentF = (float)value;
    timer.current = value;
    timer.previous = value - 1;
}

static inline void StopBombCardBonus()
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

int StartBombEffect(BombState *state)
{
    state->radius = 32.0f;
    state->duration = 10.0f;
    state->effectId = static_cast<AnmResource *>(g_EnemyMgrMini->field65DDC)->CreateVmByScript(36, 0, 23, 0);
    SetBombProtection(200);
    BombActorCounterView *counter = g_BombActorCounter;
    ++counter->count;
    state->position = th128::g_EnemyFramePlayer->position;
    StopBombCardBonus();
    ++counter->count;
    g_SoundManager.PlaySfxWithPan(51, th128::g_EnemyFramePlayer->position.x);
    state->worldId = g_BombGuiResources->resource->Create(23, 1, reinterpret_cast<const CoreFloat3 *>(&state->position));
    th128::Ow10ScreenEffect *effect = new th128::Ow10ScreenEffect;
    if (effect != 0)
    {
        memset(effect, 0, sizeof(*effect));
        effect->flags |= 2;
        effect->calcElem = g_Chain->CreateAndRegisterCalcImmediate(th128::Ow10ShakeBCalc, effect, 15);
        effect->calcElem->onDeletion = th128::Ow10EffectDeleted;
        effect->timer.Initialize();
        effect->timer.currentF = 0.0f;
        effect->timer.current = 0;
        effect->timer.previous = -1;
        effect->type = 8;
        effect->duration = 2;
        effect->param20 = 10;
        effect->param24 = 60;
        effect->param28 = 30;
    }
    return 0;
}

int ActivateBombState()
{
    BombState *state = g_BombState;
    if (state->active != 0)
        return -1;
    state->active = 1;
    state->timer14.Initialize();
    state->timer14.currentF = 0.0f;
    state->timer14.current = 0;
    state->timer14.previous = -1;
    if ((g_CardInf->flags & 1u) != 0 && g_CardInf->timer.current >= 60)
        state->cardActive = 1;
    else
        state->cardActive = 0;
    g_SoundManager.PlaySfxWithPan(46, th128::g_EnemyFramePlayer->position.x);
    if (th128::g_GcwGrazeA + th128::g_GcwGrazeB * 2 == 0)
        StartBombEffect(state);
    return 0;
}
