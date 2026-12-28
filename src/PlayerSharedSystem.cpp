#include "PlayerFrameHandlers.hpp"
#include "PlayerShotPool.hpp"
#include "PlayerUpdate.hpp"
#include "PlayerStageReset.hpp"
#include "AnmVmView.hpp"
#include "AnmHelpers.hpp"
#include "AngleMath.hpp"
#include <string.h>

namespace th128 {
namespace {
static_assert(offsetof(PlayerUpdateState, unknownFA8) == 0xFA8 &&
    offsetof(PlayerUpdateState, effectId) == 0xFA8 + 256 * sizeof(PlayerShotSlot),
    "player shot pool extent");

inline AnmVm *FindShotVm(AnmId id) {
    if (id.id != 0) {
        for (AnmVmListNode *node = g_AnmManager->worldVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
        for (AnmVmListNode *node = g_AnmManager->uiVms; node != 0; node = node->next) {
            if (node->vm->id == id.id)
                return node->vm;
        }
    }
    return 0;
}

// Polar shots derive their velocity each frame; orbiting shots advance the
// orbit instead.
__forceinline void AdvanceShotVelocity(CoreMotionState &motion) {
    if ((motion.flags & 1u) == 0) {
        reinterpret_cast<CoreFloat2 *>(&motion.vel)->FromPolar(motion.angle, motion.speed * g_TimeScale);
        motion.vel.z = 0.0f;
    } else {
        motion.radius += motion.radiusVel * g_TimeScale;
        motion.angle = NormalizeAngle(NormalizeAngle(motion.speed * g_TimeScale + motion.angle));
    }
}

inline void RetireShotWithMissingVm(PlayerShotSlot &shot) {
    AnmManager *manager = g_AnmManager;
    memset(&shot.state, 0, sizeof(shot.state));
    const AnmId secondary = {shot.secondaryVm.id};
    AnmVm *other = manager->GetVmById(secondary);
    if (other != 0) {
        other->flags |= 0x20000000u;
        if (other->childNode.previous == 0) {
            for (AnmVmListNode *child = other->childNode.next; child != 0; child = child->next)
                child->vm->flags |= 0x20000000u;
        }
    }
    shot.primaryVm.id = 0;
    shot.secondaryVm.id = 0;
}
}

static __forceinline void AdvanceShotMotion(CoreMotionState &motion)
{
    AdvanceShotVelocity(motion);
    motion.StepPosition();
}

// Normal shot scripts supply one of the four supported view modes.
static __forceinline void BuildShotCorners(AnmVm *vm, ZunVec3 *corners)
{
    switch ((vm->flags >> 24) & 0x1Fu) {
    case 0:
        BuildAnmVmViewCornersMode0(vm, &corners[0].x, &corners[1].x, &corners[2].x, &corners[3].x);
        break;
    case 1:
        BuildAnmVmViewCornersMode1(vm, &corners[0].x, &corners[1].x, &corners[2].x, &corners[3].x);
        break;
    case 2:
    case 3:
        BuildAnmVmViewCornersMode23(vm, &corners[0].x, &corners[1].x, &corners[2].x, &corners[3].x);
        break;
    }
}

int __stdcall UpdatePlayerSharedSystem(PlayerUpdateState *player) {
    PlayerShotSlot *shot = reinterpret_cast<PlayerShotSlot *>(player->unknownFA8);
    for (int i = 0; i < 256; ++i, ++shot) {
        if (shot->state == 0)
            continue;
        shot->field058 = 0;
        const ShotUpdateCallback update = shot->definition->update;
        if (update != 0) {
            update(reinterpret_cast<ShotUpdatePlayer *>(g_PlayerStageReset),
                reinterpret_cast<ShotUpdateShot *>(shot));
        }

        AdvanceShotMotion(shot->motion);
        CoreMotionState &motion = shot->motion;

        AnmVm *vm = FindShotVm(shot->primaryVm);
        if (vm == 0) {
            RetireShotWithMissingVm(*shot);
            continue;
        }
        if (shot->definition->kind != 2) {
            ZunVec3 corners[4];
            BuildShotCorners(vm, corners);
            if (shot->age.current >= 10 &&
                (corners[0].x <= 128.0f || corners[0].x >= 512.0f || corners[0].y <= 16.0f || corners[0].y >= 464.0) &&
                (corners[1].x <= 128.0f || corners[1].x >= 512.0f || corners[1].y <= 16.0f || corners[1].y >= 464.0) &&
                (corners[2].x <= 128.0f || corners[2].x >= 512.0f || corners[2].y <= 16.0f || corners[2].y >= 464.0) &&
                (corners[3].x <= 128.0f || corners[3].x >= 512.0f || corners[3].y <= 16.0f || corners[3].y >= 464.0)) {
                if (shot->definition->kind != 3 || motion.pos.x <= -224.0 ||
                    motion.pos.x >= 224.0 || shot->motion.pos.y < -64.0f) {
                    AnmHelpers::DeleteVmByIdPtr(&shot->primaryVm);
                    shot->state = 0;
                    continue;
                }
            }
        }

        vm->position.x = (float)(motion.pos.x + 128.0 + 192.0);
        vm->position.y = (float)(shot->motion.pos.y + 16.0);
        vm->position.z = shot->motion.pos.z;
        if (shot->secondaryVm.id != 0) {
            AnmVm *other = g_AnmManager->GetVmById(shot->secondaryVm);
            if (other == 0) {
                shot->secondaryVm.id = 0;
            } else {
                other->position.x = (float)(motion.pos.x + 128.0 + 192.0);
                other->position.y = (float)(shot->motion.pos.y + 16.0);
                other->position.z = shot->motion.pos.z;
            }
        }
        if ((vm->flags & 0x40000000u) != 0) {
            vm->unknown02C = shot->motion.angle;
            vm->flags |= 4u;
        }
        shot->age.previous = shot->age.current;
        if (*shot->age.gameSpeed > (double)0.99f && *shot->age.gameSpeed < 1.01f) {
            ++shot->age.current;
            shot->age.currentF = (float)(shot->age.currentF + 1.0);
        } else {
            shot->age.currentF += *shot->age.gameSpeed;
            shot->age.current = (int)shot->age.currentF;
        }
    }
    return 0;
}

} // namespace th128
