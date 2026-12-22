#include "PlayerShotPool.hpp"
#include "PlayerUpdate.hpp"
#include "PlayerStageReset.hpp"
#include "PlayerOptionOrbit.hpp"
#include "CleanBatchB.hpp"
#include "AngleMath.hpp"
#include "AngleConstants.hpp"
#include "Rng.hpp"
#include "SoundManager.hpp"
#include "Supervisor.hpp"

extern Rng g_AnmEffectRng; // 0x004D2AE0, the shared game RNG

namespace th128 {
namespace {
static_assert(offsetof(PlayerUpdateState, unknownFA8) == 0xFA8 &&
    offsetof(PlayerUpdateState, effectId) == 0xFA8 + 256 * sizeof(PlayerShotSlot), "shot pool extent");
static_assert(offsetof(PlayerUpdateState, unknown43924) == 0x43924 &&
    offsetof(PlayerOptionOrbitState, heading) == 0xA8, "option shot inputs");

inline PlayerUpdateState *CurrentPlayer() {
    return reinterpret_cast<PlayerUpdateState *>(g_PlayerStageReset);
}

inline int &OptionShotGate(PlayerUpdateState *player, int option) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(player) + 0x43920 + option * sizeof(int));
}

inline float SignedShotRandom(unsigned int sample) {
    return (float)((float)sample * (2.0 / 4294967296.0) - 1.0);
}
}

// 0x0043E590: set up a free shot slot from its definition. SpawnPlayerShot
// carries the same code inline; nothing calls this copy.
int __stdcall InitializePlayerShot(PlayerShotSlot *shot, const ZunVec3 *origin,
    const PlayerShotDefinition *definition, int tick)
{
    shot->state = 1;
    shot->definition = definition;
    shot->age.Initialize();
    shot->age.currentF = 0.0f;
    shot->age.current = 0;
    shot->age.previous = -1;
    shot->damage = definition->damage;
    shot->width = definition->width;
    shot->height = definition->height;

    CoreMotionState &motion = shot->motion;
    PlayerUpdateState *positionOwner = CurrentPlayer();
    const int option = definition->optionIndex;
    if (option == 0) {
        motion.pos = *reinterpret_cast<const CoreFloat3 *>(origin);
    } else {
        const PlayerOption &start = positionOwner->options[option - 1];
        const CoreFloat3 point = {(float)(start.previousPosition.x * 0.0078125),
            (float)(start.previousPosition.y * 0.0078125), 0.0f};
        motion.pos = point;
    }
    motion.speed = definition->speed;
    if (definition->angle < 995.0 || option == 0) {
        motion.angle = NormalizeAngle(NormalizeAngle(definition->angle));
    } else {
        const PlayerOptionOrbitState &start =
            reinterpret_cast<const PlayerOptionOrbitState &>(positionOwner->options[option - 1]);
        if (!(definition->angle < 1000.0)) {
            const float heading = start.heading;
            const float jitter = SignedShotRandom(g_AnmEffectRng.GetU32());
            const float angle = (float)(jitter * kPi / 12.0 + heading);
            motion.angle = NormalizeAngle(NormalizeAngle(angle));
            const float speedJitter = SignedShotRandom(g_AnmEffectRng.GetU32());
            motion.speed = (float)(speedJitter + speedJitter + definition->speed);
        } else if (definition->angle >= 995.0) {
            motion.angle = NormalizeAngle(NormalizeAngle(start.heading));
        }
    }
    motion.UpdateVelocity();
    motion.pos.x += definition->offsetX - motion.vel.x;
    motion.pos.y += definition->offsetY - motion.vel.y;

    shot->primaryVm = CurrentPlayer()->resource->CreateVmByScript(
        definition->scriptIndex + 5, 0, 23, 0);
    AnmVm *vm = g_AnmManager->GetVmById(shot->primaryVm);
    if (vm == 0)
        shot->primaryVm.id = 0;
    // Registration supplies a live primary VM for the rest of the original path.
    if ((vm->flags & 0x40000000u) != 0) {
        vm->unknown02C = definition->angle;
        vm->flags |= 4u;
    }
    if (definition->kind == 2)
        shot->secondaryVm = CurrentPlayer()->resource->CreateVmByScript(8, 0, 23, 0);
    else
        shot->secondaryVm.id = 0;
    if (definition->onStart != 0) {
        definition->onStart(reinterpret_cast<ShotUpdatePlayer *>(g_PlayerStageReset),
            reinterpret_cast<ShotUpdateShot *>(shot), tick);
    }
    if (definition->soundId >= 0)
        g_SoundManager.PlaySfxWithPan(definition->soundId, motion.pos.x);
    vm->position.x = (float)(motion.pos.x + 128.0 + 192.0);
    vm->position.y = (float)(motion.pos.y + 16.0);
    vm->position.z = motion.pos.z;
    return 0;
}
} // namespace th128
