#include "PlayerUpdate.hpp"
#include "PlayerFrameHandlers.hpp"
#include "PlayerStageReset.hpp"
#include "SupervisorPauseHelpers.hpp"
#include "BombState.hpp"
#include "BombActivate.hpp"
#include "BombGridReset.hpp"
#include "UpdateTimer.hpp"
#include "SoundManager.hpp"
#include "LaserMotherHelpers.hpp"
#include "ZeroCallMedium.hpp"
#include "ZeroCallMedium8.hpp"
#include "AngleMath.hpp"

namespace th128 {
static inline float ScaleFrames(const float &speed, const float &frames)
{
    return speed * frames;
}
static inline void AddPlayerTimer(ZunTimer &timer, float frames)
{
    timer.previous = timer.current;
    float *speed = timer.gameSpeed;
    if (*speed > (double)0.99f && *speed < 1.01f) {
        timer.currentF += frames;
    } else {
        timer.currentF += ScaleFrames(*speed, frames);
    }
    timer.current = (int)timer.currentF;
}
static inline void AdvancePlayerTimer(ZunTimer &timer)
{
    int nextCurrent = timer.current;
    float *const speed = timer.gameSpeed;
    timer.previous = nextCurrent;
    if (*speed > (double)0.99f && *speed < 1.01f)
    {
        float nextCurrentF = timer.currentF;
        ++nextCurrent;
        nextCurrentF += 1.0f;
        timer.current = nextCurrent;
        timer.currentF = nextCurrentF;
    }
    else
    {
        const float nextCurrentF = *speed + timer.currentF;
        timer.currentF = nextCurrentF;
        timer.current = (int)nextCurrentF;
    }
}
static __forceinline void AdvanceMotion(CoreMotionState &motion)
{
    if ((motion.flags & 1u) == 0) {
        reinterpret_cast<CoreFloat2 *>(&motion.vel)->FromPolar(motion.angle, motion.speed * g_TimeScale);
        motion.vel.z = 0.0f;
    } else {
        motion.radius += motion.radiusVel * g_TimeScale;
        motion.angle = NormalizeAngle(NormalizeAngle(motion.speed * g_TimeScale + motion.angle));
    }
    motion.StepPosition();
}
struct PlayerVector : ZunVec3 {
    PlayerVector(float px, float py, float pz) { x = px; y = py; z = pz; }
};
static inline PlayerVector PlayerSubtract(const ZunVec3 &a, const ZunVec3 &b)
{
    return PlayerVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
static inline PlayerVector PlayerAdd(const ZunVec3 &a, const ZunVec3 &b)
{
    return PlayerVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline PlayerVector PlayerScale(const ZunVec3 &a, float scale)
{
    return PlayerVector(a.x * scale, a.y * scale, a.z * scale);
}
static inline void StopPlayerQueuedSound(int id)
{
    int slot = 0;
    for (; slot < 12; ++slot) {
        if (g_SoundManager.queuedIds[slot] < 0) break;
        if (g_SoundManager.queuedIds[slot] == id) {
            g_SoundManager.queuedCounts[slot] = -1;
            return;
        }
    }
    if (slot < 12) {
        g_SoundManager.queuedIds[slot] = id;
        g_SoundManager.queuedCounts[slot] = -1;
    }
}
static inline AnmVm *FindBlockedPlayerVm(AnmId id)
{
    if (id.id == 0) return 0;
    for (AnmVmListNode *node = g_AnmManager->worldVms; node != 0; node = node->next)
        if (node->vm->id == id.id) return node->vm;
    for (AnmVmListNode *node = g_AnmManager->uiVms; node != 0; node = node->next)
        if (node->vm->id == id.id) return node->vm;
    return 0;
}
static inline void DeleteBlockedPlayerVm(AnmId *id)
{
    AnmVm *vm = FindBlockedPlayerVm(*id);
    if (vm != 0) {
        vm->flags |= 0x20000000u;
        if (vm->childNode.previous == 0)
            for (AnmVmListNode *node = vm->childNode.next; node != 0; node = node->next)
                node->vm->flags |= 0x20000000u;
    }
    id->id = 0;
}

static __forceinline void PublishPlayerBounds(PlayerUpdateState *player)
{
    const ZunVec3 &center = player->position;
    player->primaryMin = PlayerSubtract(center, player->primaryExtent);
    player->primaryMax = PlayerAdd(player->position, player->primaryExtent);
    player->halfSecondaryMin = PlayerSubtract(center, PlayerScale(player->secondaryExtent, 0.5f));
    player->halfSecondaryMax = PlayerAdd(center, PlayerScale(player->secondaryExtent, 0.5f));
    player->tertiaryMin = PlayerSubtract(center, player->tertiaryExtent);
    player->tertiaryMax = PlayerAdd(center, player->tertiaryExtent);
    player->secondaryMin = PlayerSubtract(center, player->secondaryExtent);
    const ZunVec3 &extent = player->secondaryExtent;
    player->secondaryMax = PlayerVector(extent.x + center.x, player->position.y + extent.y, player->position.z + extent.z);
}

int __stdcall UpdatePlayerState(PlayerUpdateState *player)
{
    switch (player->state) {
    case 0: {
        int y = 480 * 128 - (player->stateTimer.current * (80 * 128)) / 60;
        player->fixedPosition.y = y;
        player->position.y = (float)(y * 0.0078125);
        reinterpret_cast<SpPlayer *>(player)->ResetAllOptFlags();
        player->horizontalState = 0;
        player->verticalState = 0;
        if (player->stateTimer.current >= 30) {
            CancelPlayerBullets();
            LmLaserMgr::CancelAll(0, 1);
        } else {
            float radius = (float)(player->stateTimer.current * 512.0 / 30.0 + 64.0);
            LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&player->respawnPosition), radius, 0, 1);
            LmLaserMgr::CancelInCircle(reinterpret_cast<const LmVec3 *>(&player->respawnPosition), (float)(radius * 0.25), 0, 0);
        }
        if (player->stateTimer.current < 60) break;
        player->state = 1;
        SetUpdateTimerCurrent(&player->stateTimer, 0);
    }
    case 1: {
        if (g_PlayerUpdateGui != 0 && g_PlayerUpdateGui->dialog == 0 &&
            g_PlayerUpdateStage != 0 && g_PlayerUpdateStage->running != 0 &&
            g_BombState != 0 && g_BombState->active == 0 &&
            g_PlayerUpdateGame.fB0 >= 10000 && (g_PlayerUpdateButtons & 2u) != 0) {
            ActivateBombState();
            GtDecrementBomb();
            AdjustPlayerBombGauge(-10000);
            ZcGuiUpdateMeterAnms(reinterpret_cast<ZcGui *>(g_PlayerUpdateGui));
            reinterpret_cast<PlayerStageResetState *>(player)->RebuildOptions();
        }
        if (player->stateTimer.current < 30) {
            CancelPlayerBullets();
            LmLaserMgr::CancelAll(0, 1);
        }
        PlayerUpdateDialog *dialog = g_PlayerUpdateGui->dialog;
        if (dialog != 0) {
            if (g_AnmManager->GetVmById(dialog->vmId) != 0) break;
            dialog->vmId.id = 0;
        }
        player->MoveFromInput();
        break;
    }
    case 4:
        if (player->stateTimer.current >= 8) {
            player->HandleDeath();
            ++g_PlayerUpdateStage->deaths;
            g_PlayerUpdateStage->field018 = 0;
        } else {
            if (player->cooldown.current > 0) {
                SetUpdateTimerCurrent(&player->cooldown, 0);
                g_SoundManager.StopSfx(31);
                g_SoundManager.StopSfx(70);
            }
            if (g_BombState != 0 && g_BombState->active == 0 &&
                g_PlayerUpdateGame.fB0 >= 10000 && (g_PlayerUpdateButtons & 2u) != 0) {
                SetUpdateTimerCurrent(&player->stateTimer, 60);
                ActivateBombState();
                GtDecrementBomb();
                AdjustPlayerBombGauge(-10000);
                player->state = 1;
            }
            break;
        }
    case 2:
        if (player->stateTimer.current >= 30) {
            if (g_PlayerUpdateGame.fA4 < 0) {
                if (g_PlayerUpdateReplay->mode != 1) BeginGameFailure();
                else BeginReplayFailure();
            } else {
                player->state = 0;
                g_TimeScale = 1.0f;
                reinterpret_cast<BombItemEmitter *>(player)->Emit(&player->position, 32.0f, 16.0f, 30, 150, 0);
                if (g_PlayerUpdateGame.f44 < 2) g_PlayerUpdateGame.Set44AndUpdateGui();
                player->respawnPosition = player->position;
                player->position.x = 0.0f;
                player->position.y = 480.0f;
                player->fixedPosition.x = 0;
                player->fixedPosition.y = 480 * 128;
                SetUpdateTimerCurrent(&player->protection, 280);
                SetUpdateTimerCurrent(&player->stateTimer, 0);
            }
        }
        break;
    case 3:
        if (player->stateTimer.current == 4) break;
        if (player->stateTimer.current == 15) LmLaserMgr::CancelAll(1, 0);
        break;
    }

    player->speed = 1.0f;
    PlayerUpdateVolume *cursor = player->volumes;
    for (int i = 0; i < 2000; ++i, ++cursor) {
        PlayerUpdateVolume &volume = *cursor;
        if ((volume.flags & 1u) == 0) continue;
        AdvanceMotion(volume.motion);
        volume.radius += volume.radiusStep;
        volume.secondaryRadius += volume.secondaryStep;
        AddPlayerTimer(volume.timer, -1.0f);
        if (volume.timer.current <= 0) volume.flags &= ~1u;
    }
    if (player->protection.current > 0) {
        AddPlayerTimer(player->protection, -1.0f);
        if (player->stateTimer.current != player->stateTimer.previous && player->stateTimer.current % 3 == 0) {
            player->vms[0].secondaryColor = 0xFF0000FFu;
            player->vms[0].flags = (player->vms[0].flags & ~0x20000u) | 0x10000u;
        } else player->vms[0].flags &= ~0x30000u;
    } else player->vms[0].flags &= ~0x30000u;
    if ((player->flags & 8u) != 0 && player->stateTimer.current != player->stateTimer.previous &&
        player->stateTimer.current % 2 == 0) {
        player->vms[0].secondaryColor = 0xFF000000u;
        player->vms[0].flags = (player->vms[0].flags & ~0x20000u) | 0x10000u;
    } else player->vms[0].flags &= ~0x30000u;
    player->vms[0].Update();
    AnmVm &overlay = player->vms[1];
    if (overlay.resource != 0)
        Zc8AnmSetSprite(reinterpret_cast<Zc8AnmVm *>(&overlay),
            reinterpret_cast<Zc8AnmLoaded *>(overlay.resource), player->vms[0].anmFileIndex + 79);

    PublishPlayerBounds(player);
    AdvancePlayerTimer(player->stateTimer);
    AdvancePlayerTimer(player->aliveTimer);

    PlayerUpdateStage *const stage = g_PlayerUpdateStage;
    if (g_PlayerUpdateGui->dialog == 0) {
        if (stage != 0 && stage->running != 0 && player->stateTimer.current % 60 == 0) {
            int &rank = g_PlayerUpdateGame.f70;
            const int next = rank + 1;
            rank = next;
            if (next > 1024) rank = 1024;
            else if (next < -1024) rank = -1024;
        }
        if (g_PlayerUpdateGui->dialog == 0 && stage != 0 && stage->running != 0 &&
            (g_PlayerUpdateGui->flags & 8u) == 0) {
            UpdatePlayerActiveSystem(player);
            UpdatePlayerSharedSystem(player);
            return 1;
        }
    }
    player->chargeTimer.Initialize();
    player->chargeTimer.current = -1;
    player->chargeTimer.currentF = -1.0f;
    player->chargeTimer.previous = -2;
    player->volumeGate = 0;
    player->volumeByte = 0;
    player->cooldown.Initialize();
    player->cooldown.current = 0;
    player->cooldown.currentF = 0.0f;
    player->cooldown.previous = -1;
    StopPlayerQueuedSound(31);
    StopPlayerQueuedSound(70);
    if (player->indicatorId.id != 0) DeleteBlockedPlayerVm(&player->indicatorId);
    UpdatePlayerSharedSystem(player);
    return 1;
}
}
