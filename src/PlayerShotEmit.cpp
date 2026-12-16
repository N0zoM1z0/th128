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

int __stdcall SpawnPlayerShot(const ZunVec3 *origin, PlayerUpdateState *player,
    const PlayerShotDefinition *definition, int tick) {
    if (definition->kind == 2 && OptionShotGate(player, definition->optionIndex) != 0)
        return 0;
    PlayerShotSlot *shot = reinterpret_cast<PlayerShotSlot *>(player->unknownFA8);
    int index = 0;
    while (shot->state != 0) {
        ++shot;
        if (++index >= 256)
            return 0;
    }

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
        motion.pos.x = origin->x;
        motion.pos.y = origin->y;
        motion.pos.z = origin->z;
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

    AnmResource *resource = CurrentPlayer()->resource;
    const int script = definition->scriptIndex + 5;
    g_Supervisor.EnterCriticalSection(9);
    ++resource->activeVmCount;
    AnmVm *allocated = AllocateAnmVm();
    const ZunVec3 zero = {0.0f, 0.0f, 0.0f};
    allocated->stateFlags |= 2u;
    allocated->scriptState = 23;
    allocated->position = zero;
    resource->BindVmScript(allocated, script);
    const AnmId id = allocated->RegisterWorldVmAtTail();
    g_Supervisor.LeaveCriticalSection(9);
    shot->primaryVm = id;

    AnmVm *vm = 0;
    if (id.id != 0) {
        AnmManager *manager = g_AnmManager;
        for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
            vm = node->vm;
            if (vm->id == id.id)
                goto FoundVm;
        }
        for (AnmVmListNode *node = manager->uiVms; node != 0; node = node->next) {
            vm = node->vm;
            if (vm->id == id.id)
                goto FoundVm;
        }
        vm = 0;
    }
FoundVm:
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
    if (definition->kind == 2)
        OptionShotGate(player, definition->optionIndex) = 1;
    return 0;
}

// 0x004407D0 is a distinct FSINCOS owner used by the burst callback.
struct ShotBurstOffset {
    float x, y;
    __declspec(noinline) void FromPolar(float angle, float radius);
};

void ShotBurstOffset::FromPolar(float angle, float radius) {
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}

extern PlayerShotDefinition g_PlayerShotBurstDefinition; // 0x004B74F0

int __fastcall SpawnPlayerShotBurst(ShotUpdatePlayer *, PlayerShotSlot *shot, int) {
    float angle = NormalizeAngle((float)(SignedShotRandom(g_AnmEffectRng.GetU32()) * kPi));
    for (int remaining = 6; remaining != 0; --remaining) {
        g_PlayerShotBurstDefinition.angle = angle;
        ZunVec3 origin;
        origin.z = 0.0f;
        reinterpret_cast<ShotBurstOffset &>(origin).FromPolar(angle, 12.0f);
        origin.x = shot->motion.pos.x + origin.x;
        origin.y = shot->motion.pos.y + origin.y;
        origin.z = shot->motion.pos.z + origin.z;
        SpawnPlayerShot(&origin, CurrentPlayer(), &g_PlayerShotBurstDefinition, 0);
        angle = NormalizeAngle((float)(angle + (double)1.0471976f));
    }
    return 0;
}

int FirePlayerChargeShots(PlayerUpdateState *player, int tick) {
    const int rank = g_PlayerOptionGauge.GetRank();
    const CbbStageTableHdr *table = reinterpret_cast<const CbbStageTableHdr *>(player->optionData);
    const PlayerShotDefinition *shot = reinterpret_cast<const PlayerShotDefinition *>(table->entries[rank].offset);
    for (; shot->interval >= 0; ++shot) {
        if (tick % shot->interval == shot->phase)
            SpawnPlayerShot(&player->position, player, shot, tick);
    }
    return 0;
}

} // namespace th128
