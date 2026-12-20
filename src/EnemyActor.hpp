#pragma once

#include "Spt.hpp"
#include "EnemyExtension.hpp"

namespace th128 {
struct EnemyActor;

struct ActorPolarInterpolation : EmInterp2D {
    ActorPolarInterpolation() { timer.flags &= ~1u; }
};
struct ActorShooter : EnemyShooter {
    ActorShooter();
};

struct EnemyActorData {
    CoreMotionState previous, current, relative, absolute;
    float hitbox[4];
    AnmId animations[16];
    CoreFloat3 animationOffsets[16];
    int animationParents[16];
    int animationResourceIndex, boundAnimationResource, boundAnimationScript;
    int directionScript, direction, scriptGroup, layer;
    int spawnDefaults[12];
    ZunTimer age, age2;
    EmListNode listEntry;
    AnmVmVectorTransition relativePosition, absolutePosition;
    ActorPolarInterpolation relativePolar, absolutePolar, relativeOrbit, absoluteOrbit;
    ActorPolarInterpolation relativeEllipse, absoluteEllipse;
    ActorShooter shooters[16];
    EnemyShooterPosition shooterOffsets[16], shooterOrigins[16];
    float width, height, boundsCenterX, boundsCenterY, boundsWidth, boundsHeight;
    int initialHp;
    EclHp hp;
    DropArea drops;
    int deathSound, deathScript, deathResource, flashTicks, unknown3E98, hitSound;
    ZunTimer damageProtection, collisionProtection;
    int unknown3EC8;
    ZunTimer trailingTimer;
    unsigned int unknown3EE0, flags, flags2;
    int field3EEC, field3EF0, bossSlot;
    float pointBlankRadiusSquared;
    EnemyExtensionInterrupt interrupts[8];
    SptInf *vm;
    EnemyFrameMesh *mesh;
    float meshRadiusGoal, meshRadius;
    unsigned int meshColor;
    float meshPhaseX, meshPhaseY;
    const char *deathSub;
    int field3F9C;
    EnemyAfterScript afterScript;
    int afterScriptMode;
    int (__thiscall *damage)(EnemyExtensionData *);
    void (__thiscall *collision)(EnemyExtensionData *);
};

// The six-slot EnemyInf table belongs to this owning layout. The individual
// override bodies and deleting destructor are tracked separately.
struct EnemyActor : SptInf {
    EnemyActor(const char *subName);
    virtual int Slot00();
    virtual int Slot01(int argument);
    virtual int Slot02(int argument);
    virtual float Slot03(int argument);
    virtual int Slot04(int argument);
    virtual ~EnemyActor();

    void (__thiscall *onDeath)(EnemyActor *);
    unsigned int id;
    int field11C4;
    EnemyActorData data;
};

static_assert(sizeof(ActorShooter) == 0x380, "embedded shooter");
static_assert(sizeof(ActorPolarInterpolation) == 0x3C, "polar interpolation size");
static_assert(sizeof(EnemyActorData) == 0x3FB0, "complete actor data");
static_assert(offsetof(EnemyActor, data) == 0x11C8, "actor data base");
static_assert(offsetof(EnemyActorData, shooters) == 0x4A0, "shooter array");
static_assert(offsetof(EnemyActorData, drops) == 0x3E54, "drop area");
static_assert(offsetof(EnemyActorData, interrupts) == 0x3EFC, "interrupt array");
static_assert(offsetof(EnemyActorData, vm) == 0x3F7C, "script back pointer");
static_assert(sizeof(EnemyActor) == 0x5178, "spawn allocation size");
}
