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

struct PlayerShotArena {
    unsigned char beforePool[0xFA8];
    PlayerShotSlot slots[256];
    unsigned char betweenPoolAndGates[0x43920 - 0xFA8 - 256 * sizeof(PlayerShotSlot)];
    int optionGateBase;

    int &OptionGate(int option) {
        unsigned char *base = reinterpret_cast<unsigned char *>(this);
        return *reinterpret_cast<int *>(base + offsetof(PlayerShotArena, optionGateBase) + option * sizeof(int));
    }
};
static_assert(offsetof(PlayerShotArena, optionGateBase) == 0x43920, "option shot gate base");

inline PlayerUpdateState *CurrentPlayer() {
    return reinterpret_cast<PlayerUpdateState *>(g_PlayerStageReset);
}

static __forceinline void PlacePlayerShot(PlayerShotSlot &shot, const ZunVec3 &origin)
{
    const CoreFloat3 &point = reinterpret_cast<const CoreFloat3 &>(origin);
    shot.motion.pos = point;
}

static __forceinline void PlacePlayerOptionShot(PlayerShotSlot &shot, const PlayerOptionFixedPosition &previous)
{
    const CoreFloat3 point = {(float)(previous.x * 0.0078125),
        (float)(previous.y * 0.0078125), 0.0f};
    shot.motion.pos = point;
}

inline float SignedShotRandom(unsigned int sample) {
    return (float)((float)sample * (2.0 / 4294967296.0) - 1.0);
}
}

static __forceinline AnmVm *LookupPrimaryShotAnimation(unsigned int key)
{
    if (key == 0)
        return 0;
    AnmManager *manager = g_AnmManager;
    for (AnmVmListNode *node = manager->worldVms; node != 0; node = node->next) {
        if (node->vm->id == key)
            return node->vm;
    }
    AnmVmListNode *node = manager->uiVms;
    while (node != 0 && node->vm->id != key)
        node = node->next;
    return node != 0 ? node->vm : 0;
}

static __forceinline AnmVm *ResolvePrimaryShotAnimation(AnmId &slot)
{
    const AnmId recorded = slot;
    AnmVm *const vm = LookupPrimaryShotAnimation(recorded.id);
    if (vm == 0)
        slot.id = 0;
    return vm;
}

static __forceinline void CreateSecondaryShotAnimation(AnmId &destination, AnmResource *resource)
{
    const AnmId created = resource->CreateVmByScript(8, 0, 23, 0);
    destination.id = created.id;
}

int __stdcall SpawnPlayerShot(PlayerUpdateState *player, const ZunVec3 *origin,
    const PlayerShotDefinition *definition, int tick) {
    PlayerShotArena &arena = *reinterpret_cast<PlayerShotArena *>(player);
    PlayerShotSlot *shot = arena.slots;
    if (definition->kind == 2 && arena.OptionGate(definition->optionIndex) != 0)
        return 0;
    int index = 0;
    do {
        if (shot->state == 0)
            goto InitializeShot;
        ++shot;
    } while (++index < 256);
    return 0;
InitializeShot:
    shot->state = 1;
    shot->definition = definition;
    shot->age.Initialize();
    shot->age.currentF = 0.0f;
    shot->age.current = 0;
    shot->age.previous = -1;
    shot->damage = definition->damage;
    shot->width = definition->width;
    shot->height = definition->height;

    PlayerUpdateState *positionOwner = CurrentPlayer();
    if (definition->optionIndex == 0) {
        PlacePlayerShot(*shot, *origin);
    } else {
        const PlayerOptionFixedPosition &previous =
            positionOwner->options[definition->optionIndex - 1].previousPosition;
        PlacePlayerOptionShot(*shot, previous);
    }
    shot->motion.speed = definition->speed;
    if (definition->angle < 995.0 || definition->optionIndex == 0) {
        shot->motion.angle = NormalizeAngle(NormalizeAngle(definition->angle));
    } else {
        if (definition->angle >= 1000.0) {
            const float heading = reinterpret_cast<const PlayerOptionOrbitState &>(
                positionOwner->options[definition->optionIndex - 1]).heading;
            const float jitter = SignedShotRandom(g_AnmEffectRng.GetU32());
            const float angle = (float)(jitter * kPi / 12.0 + heading);
            shot->motion.angle = NormalizeAngle(NormalizeAngle(angle));
            const float speedJitter = SignedShotRandom(g_AnmEffectRng.GetU32());
            shot->motion.speed = (float)(speedJitter + speedJitter + definition->speed);
        } else if (definition->angle >= 995.0) {
            const float heading = reinterpret_cast<const PlayerOptionOrbitState &>(
                positionOwner->options[definition->optionIndex - 1]).heading;
            shot->motion.angle = NormalizeAngle(NormalizeAngle(heading));
        }
    }
    CoreMotionState &motion = shot->motion;
    motion.UpdateVelocity();
    motion.pos.x += definition->offsetX - shot->motion.vel.x;
    shot->motion.pos.y += definition->offsetY - shot->motion.vel.y;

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
    const unsigned int issued = allocated->RegisterWorldVmAtTail().id;
    g_Supervisor.LeaveCriticalSection(9);
    shot->primaryVm.id = issued;
    AnmVm *const vm = ResolvePrimaryShotAnimation(shot->primaryVm);
    // Registration supplies a live primary VM for the rest of the original path.
    if ((vm->flags & 0x40000000u) != 0) {
        vm->unknown02C = definition->angle;
        vm->flags |= 4u;
    }
    if (definition->kind == 2) {
        CreateSecondaryShotAnimation(shot->secondaryVm, CurrentPlayer()->resource);
    } else {
        shot->secondaryVm.id = 0;
    }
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
        arena.OptionGate(definition->optionIndex) = 1;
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
        SpawnPlayerShot(CurrentPlayer(), &origin, &g_PlayerShotBurstDefinition, 0);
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
            SpawnPlayerShot(player, &player->position, shot, tick);
    }
    return 0;
}

} // namespace th128
