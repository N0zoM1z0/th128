// Table callbacks keep their __fastcall convention; StopVmById sees a runtime interrupt.
#include "../src/PlayerShotUpdate.hpp"
#include "../src/BombGridReset.hpp"
#include "../src/BulletHelpers.hpp"
#include "../src/EnemyDropHelpers.hpp"
#include "../src/EnemyMgrMathHelpers.hpp"
#include "../src/GuiDialogHelpers.hpp"
#include "../src/PlayerReplayHelpers.hpp"
#include "../src/SoundManager.hpp"
#include "../src/UpdateTimer.hpp"

EmEnemyMgr *g_EmEnemyMgr;
DropEnemyMgr *g_DropEnemyMgr;
BombInfMini *g_BombInfMini;
PlayerMini *g_PlayerMini;
GdGuiObj *g_GdGuiObj;

// Same body as the gameplay module's; it is inlined into one callback only.
int DropEnemyMgr::HasEnemyId(int id)
{
    if (id != 0) {
        for (DropEnemyNode *n = g_DropEnemyMgr->headB8; n != 0; n = n->next) {
            if (n->obj->id == id)
                return 1;
        }
    }
    return 0;
}

volatile float g_ShotProbeSink;
__declspec(noinline) EmEnemyObj *__stdcall EmEnemyMgr::FindNearest(const EmVec2 *pos, float maxDist)
{
    g_ShotProbeSink = pos->x + maxDist;
    return 0;
}
__declspec(noinline) float __stdcall PrAngleDiffB(float a, float b)
{
    g_ShotProbeSink = a - b;
    return g_ShotProbeSink;
}
__declspec(noinline) void __stdcall SetUpdateTimerCurrent(ZunTimer *timer, int value)
{
    timer->current = value;
}

th128::ShotUpdateCallback g_ShotUpdateCallbacks[] = {
    &th128::UpdateHomingAmuletShot,
    &th128::UpdateOptionBeamShot,
    &th128::UpdateSeekingShot,
    &th128::UpdateDeceleratingShot,
    &th128::UpdateFallingShot
};
extern "C" int __stdcall PlayerShotUpdateProbe(th128::ShotUpdatePlayer *player,
    th128::ShotUpdateShot *shot, int index, short interrupt)
{
    g_AnmManager->StopVmById(shot->vm, interrupt);
    g_SoundManager.PlaySfxWithPan(index, shot->position.x);
    g_SoundManager.SetSfxPan(index, shot->position.y);
    g_SoundManager.StopSfx(index);
    g_SoundManager.StopSfx(index + 1);
    return g_ShotUpdateCallbacks[(unsigned int)index % 5](player, shot);
}
