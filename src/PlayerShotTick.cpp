#include "PlayerShotPool.hpp"
#include "PlayerStageReset.hpp"
#include "AnmVmView.hpp"
#include "AnmHelpers.hpp"

namespace th128 {
int PlayerShotSlot::Tick() {
    field058 = 0;
    if (definition->update != 0) {
        definition->update(reinterpret_cast<ShotUpdatePlayer *>(g_PlayerStageReset),
            reinterpret_cast<ShotUpdateShot *>(this));
    }
    CoreMotionState &body = motion;
    body.UpdateVelocity();
    body.StepPosition();
    AnmVm *vm = g_AnmManager->GetVmById(primaryVm);
    if (vm == 0) {
        state = 0;
        AnmHelpers::DeleteVmByIdPtr(&secondaryVm);
        secondaryVm.id = 0;
        primaryVm.id = 0;
        return 1;
    }
    if (definition->kind != 2) {
        float corners[4][3];
        BuildAnmVmViewCorners(vm, corners[0]);
        if (age.current >= 10 &&
            (corners[0][0] <= 128.0f || corners[0][0] >= 512.0f || corners[0][1] <= 16.0f || corners[0][1] >= 464.0) &&
            (corners[1][0] <= 128.0f || corners[1][0] >= 512.0f || corners[1][1] <= 16.0f || corners[1][1] >= 464.0) &&
            (corners[2][0] <= 128.0f || corners[2][0] >= 512.0f || corners[2][1] <= 16.0f || corners[2][1] >= 464.0) &&
            (corners[3][0] <= 128.0f || corners[3][0] >= 512.0f || corners[3][1] <= 16.0f || corners[3][1] >= 464.0) &&
            (definition->kind != 3 || body.pos.x <= -224.0 || body.pos.x >= 224.0 || motion.pos.y < -64.0f)) {
            AnmHelpers::DeleteVmByIdPtr(&primaryVm);
            state = 0;
            return 1;
        }
    }
    vm->position.x = (float)((double)body.pos.x + 128.0 + 192.0);
    vm->position.y = (float)((double)body.pos.y + 16.0);
    vm->position.z = body.pos.z;
    if (secondaryVm.id != 0) {
        AnmVm *other = g_AnmManager->GetVmById(secondaryVm);
        if (other == 0) {
            secondaryVm.id = 0;
        } else {
            other->position.x = (float)((double)body.pos.x + 128.0 + 192.0);
            other->position.y = (float)((double)body.pos.y + 16.0);
            other->position.z = body.pos.z;
        }
    }
    if ((vm->flags & 0x40000000u) != 0) {
        vm->unknown02C = motion.angle;
        vm->flags |= 4u;
    }
    age.Increment();
    return 0;
}
}
