#include "PlayerShotUpdate.hpp"
#include "BombGridReset.hpp"
#include "EnemyDropHelpers.hpp"
#include "EnemyMgrMathHelpers.hpp"
#include "PlayerReplayHelpers.hpp"
#include "AngleMath.hpp"
#include "BulletHelpers.hpp"
#include "GuiDialogHelpers.hpp"
#include "PlayerShotPool.hpp"
#include "SoundManager.hpp"
#include "DirectSoundStream.hpp"
#include "UpdateTimer.hpp"

#include <math.h>

namespace th128 {

// Fields of the targeted enemy object.
struct ShotUpdateTarget {
    unsigned char unknown0000[0x11C0];
    int id;                             // +11C0
    unsigned char unknown11C4[0x11FC - 0x11C4];
    float x;                            // +11FC
    float y;                            // +1200
    unsigned char unknown1204[0x50AC - 0x1204];
    unsigned int flags;                 // +50AC
};

namespace {
struct ShotOptionPoint {
    int x;                              // 1/128 units
    int y;
    unsigned char unknown08[0xE4 - 8];
};

// Player fields read by the option-bound shot.
struct ShotOwnerState {
    unsigned char unknown0000[0xECC];
    float x;                            // +0ECC
    unsigned char unknown0ED0[0x872C - 0xED0];
    ShotOptionPoint options[64];        // +872C
    unsigned char unknownC02C[0x438F8 - (0x872C + 64 * 0xE4)];
    int optionCount;                    // +438F8
    unsigned char unknown438FC[0x43900 - 0x438FC];
    int focusState;                     // +43900
    unsigned char unknown43904[0x43920 - 0x43904];
    int optionShotActive[64];           // +43920
};

struct ShotEnemyNode {
    ShotUpdateTarget *enemy;
    ShotEnemyNode *next;
};

__forceinline bool EnemyStillListed(int id)
{
    if (id != 0) {
        const unsigned char *const manager = reinterpret_cast<const unsigned char *>(g_EmEnemyMgr);
        for (ShotEnemyNode *node = *reinterpret_cast<ShotEnemyNode *const *>(manager + 0xB8);
             node != 0; node = node->next) {
            if (node->enemy->id == id)
                return true;
        }
    }
    return false;
}

struct ShotGuiState {
    unsigned char unknown0000[0x5A1C];
    int hidden;                         // +5A1C
};
}

// 0x0043FFC0: accelerate until a target is found, then steer toward it.
int __fastcall UpdateHomingAmuletShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    if (shot->state == 2)
        return 0;
    if (g_EmEnemyMgr == 0) {
        shot->target = 0;
    } else if (shot->target == 0) {
        const ZunVec3 position = shot->position;
        shot->target = reinterpret_cast<ShotUpdateTarget *>(
            EmEnemyMgr::FindNearest(reinterpret_cast<const EmVec2 *>(&position), 256.0f));
        if (shot->target != 0)
            shot->targetId = shot->target->id;
    }

    ShotUpdateTarget *const target = shot->target;
    if (target != 0) {
        if (EnemyStillListed(shot->targetId)) {
            if ((target->flags & 0x21) == 0 && (target->flags & 0x18000000) == 0) {
                const float difference = PrAngleDiffB(
                    atan2f(target->y - shot->position.y, target->x - shot->position.x), shot->angle);
                float speed = shot->speed;
                if (shot->timer.current < 60) {
                    const float error = fabsf(difference);
                    if (error >= 0.785398185253143) {
                        speed -= (double)0.2f;
                        if (speed < 4.0f)
                            speed = 4.0f;
                    } else if (error < 0.2617994f) {
                        speed += (double)0.2f;
                        if (speed > 16.0f)
                            speed = 16.0f;
                    }
                    shot->angle = NormalizeAngle(NormalizeAngle(NormalizeAngle(
                        (float)(difference * (double)0.08f) + shot->angle)));
                    shot->speed = speed;
                    return 0;
                }
                shot->speed = speed + (double)0.2f;
                return 0;
            }
            shot->target = 0;
        } else {
            shot->target = 0;
            shot->targetId = 0;
        }
    }

    float speed = shot->speed + (double)0.1f;
    if (speed > 16.0f)
        speed = 16.0f;
    shot->speed = speed;
    return 0;
}

// 0x00440210: a beam fixed to its option; it grows and ends with the option.
int __fastcall UpdateOptionBeamShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    ShotOwnerState *const owner = reinterpret_cast<ShotOwnerState *>(g_PlayerMini);
    const ShotOptionPoint &option = owner->options[shot->definition->optionIndex];
    ZunVec3 position;
    position.x = (float)(option.x * (1.0 / 128.0));
    position.y = (float)(option.y * (1.0 / 128.0));
    position.z = 0.0f;
    shot->position = position;

    if (shot->state == 2)
        return 0;

    IDirectSoundBufferStreamView *buffer =
        reinterpret_cast<IDirectSoundBufferStreamView *>(g_SoundManager.channels[0x15].buffer);
    buffer->SetPan((LONG)(owner->x * 1000.0 / 192.0));
    if (shot->length < 448.0)
        shot->length += 28.0;

    if (shot->state == 1) {
        const ShotOwnerState *const currentOwner = reinterpret_cast<const ShotOwnerState *>(g_PlayerMini);
        if (currentOwner->focusState < 0 || shot->definition->optionIndex - 1 >= currentOwner->optionCount ||
            (g_GdGuiObj != 0 && reinterpret_cast<ShotGuiState *>(g_GdGuiObj)->hidden != 0) ||
            g_EmEnemyMgr == 0) {
            shot->state = 2;
            g_AnmManager->StopVmById(shot->vm, 1);
            g_AnmManager->StopVmById(shot->secondaryVm, 1);
            reinterpret_cast<ShotOwnerState *>(g_PlayerMini)->optionShotActive[shot->definition->optionIndex] = 0;
            g_SoundManager.StopSfx(0x15);
        }
    }
    if (shot->field58 == 0 && shot->state == 1 && shot->field5C == 1) {
        g_AnmManager->StopVmById(shot->vm, 3);
        shot->field5C = 0;
    }
    return 0;
}

// 0x00440370: after a short flight, stop on a target at the same height and dash sideways.
int __fastcall UpdateSeekingShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    if (shot->state == 2)
        return 0;
    if (g_EmEnemyMgr == 0)
        shot->target = 0;
    if (shot->timer.current < 1000 && shot->timer.current >= 5) {
        if (g_EmEnemyMgr != 0) {
            shot->target = reinterpret_cast<ShotUpdateTarget *>(EmEnemyMgr::FindNearest(
                reinterpret_cast<const EmVec2 *>(&shot->position), 192.0f));
            if (shot->target != 0)
                shot->targetId = shot->target->id;
        }
        if (DropEnemyMgr::HasEnemyId(shot->targetId) == 0) {
            shot->target = 0;
            shot->targetId = 0;
        }
        if (shot->target != 0 && shot->position.y - 16.0 <= shot->target->y &&
            shot->target->y <= shot->position.y + 32.0) {
            shot->speed = 0.0f;
            shot->velocity.x = 0.0f;
            shot->velocity.y = 0.0f;
            g_AnmManager->StopVmById(shot->vm, 2);
            SetUpdateTimerCurrent(&shot->timer, 1000);
            shot->storedAngle = shot->position.x > shot->target->x ? 3.1415927f : 0.0f;
        }
    }
    if (shot->timer.current == 1004) {
        shot->speed = 24.0f;
        shot->angle = NormalizeAngle(NormalizeAngle(shot->storedAngle));
    }
    return 0;
}

// 0x00440580: slow the shot down; once it stops, retire it and leave an item burst.
int __fastcall UpdateDeceleratingShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    if (shot->state == 2)
        return 0;
    if (shot->speed > 0.0f) {
        shot->speed -= (double)0.1f;
        return 0;
    }
    shot->state = 2;
    g_AnmManager->StopVmById(shot->vm, 2);
    g_BombItemEmitter->Emit(&shot->position, 12.0f, 1.4f, 15, 4, 0);
    return 0;
}

// 0x00440690: a thrown shot under gravity, aimed along its velocity.
int __fastcall UpdateFallingShot(ShotUpdatePlayer *, ShotUpdateShot *shot)
{
    if (shot->state != 2) {
        if (g_BombInfMini->active != 0)
            shot->velocity.y -= (double)0.6f;
        else
            shot->velocity.y -= (double)0.38f;
        shot->velocity.x += shot->storedAngle;
        shot->angle = NormalizeAngle(NormalizeAngle(atan2f(shot->velocity.y, shot->velocity.x)));
        shot->speed = sqrtf(shot->velocity.x * shot->velocity.x + shot->velocity.y * shot->velocity.y);
    }
    return 0;
}

}
