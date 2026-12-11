#include "PlayerFrameHandlers.hpp"
#include "PlayerShotPool.hpp"
#include "PlayerUpdate.hpp"
#include "PlayerStageReset.hpp"
#include "AnmVmView.hpp"
#include "AnmHelpers.hpp"
#include "AngleMath.hpp"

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

inline void RetireShotWithMissingVm(PlayerShotSlot &shot) {
    shot.state = 0;
    AnmVm *other = g_AnmManager->GetVmById(shot.secondaryVm);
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

        CoreMotionState &motion = shot->motion;
        if ((motion.flags & 1u) == 0) {
            reinterpret_cast<CoreFloat2 *>(&motion.vel)->FromPolar(motion.angle, motion.speed * g_TimeScale);
            motion.vel.z = 0.0f;
        } else {
            motion.radius += motion.radiusVel * g_TimeScale;
            motion.angle = NormalizeAngle(NormalizeAngle(motion.speed * g_TimeScale + motion.angle));
        }
        motion.StepPosition();

        AnmVm *vm = FindShotVm(shot->primaryVm);
        if (vm == 0) {
            RetireShotWithMissingVm(*shot);
            continue;
        }
        if (shot->definition->kind != 2) {
            // Normal shot scripts supply one of the four supported view modes.
            ZunVec3 topLeft, topRight, bottomLeft, bottomRight;
            switch ((vm->flags >> 24) & 0x1Fu) {
            case 0:
                BuildAnmVmViewCornersMode0(vm, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
                break;
            case 1:
                BuildAnmVmViewCornersMode1(vm, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
                break;
            case 2:
            case 3:
                BuildAnmVmViewCornersMode23(vm, &topLeft.x, &topRight.x, &bottomLeft.x, &bottomRight.x);
                break;
            }
            if (shot->age.current >= 10 &&
                (topLeft.x <= 128.0f || topLeft.x >= 512.0f || topLeft.y <= 16.0f || topLeft.y >= 464.0) &&
                (topRight.x <= 128.0f || topRight.x >= 512.0f || topRight.y <= 16.0f || topRight.y >= 464.0) &&
                (bottomLeft.x <= 128.0f || bottomLeft.x >= 512.0f || bottomLeft.y <= 16.0f || bottomLeft.y >= 464.0) &&
                (bottomRight.x <= 128.0f || bottomRight.x >= 512.0f || bottomRight.y <= 16.0f || bottomRight.y >= 464.0)) {
                if (shot->definition->kind != 3 || motion.pos.x <= -224.0 ||
                    motion.pos.x >= 224.0 || motion.pos.y < -64.0f) {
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
            if (other != 0) {
                other->position.x = (float)(motion.pos.x + 128.0 + 192.0);
                other->position.y = (float)(shot->motion.pos.y + 16.0);
                other->position.z = shot->motion.pos.z;
            } else {
                shot->secondaryVm.id = 0;
            }
        }
        if ((vm->flags & 0x40000000u) != 0) {
            vm->unknown02C = motion.angle;
            vm->flags |= 4u;
        }
        ZunTimer &age = shot->age;
        age.previous = age.current;
        if (*age.gameSpeed > (double)0.99f && *age.gameSpeed < 1.01f) {
            ++age.current;
            age.currentF = (float)(age.currentF + 1.0);
        } else {
            const float value = *age.gameSpeed + age.currentF;
            age.currentF = value;
            age.current = (int)value;
        }
    }
    return 0;
}

} // namespace th128
