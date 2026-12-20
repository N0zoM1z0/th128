#include "EnemyActor.hpp"
#include "EnemySpawn.hpp"
#include "EclResource.hpp"
#include "LowFpuWaveA.hpp"
#include <string.h>

namespace th128 {
namespace {
struct ActorManagerState {
    unsigned char unknown00[0xB4];
    SptResourceInf *script;
    EmListNode *head;
    EmListNode *tail;
    int count;
    unsigned int nextId;
    unsigned int lastId;
};

inline void SetActorExtents(float (&extent)[4], int &bossSlot, float width) {
    extent[0] = width;
    bossSlot = -1;
    extent[1] = width;
    extent[2] = width;
    extent[3] = width;
}

inline void StartActorTimer(ZunTimer &timer) {
    timer.Initialize();
    timer.currentF = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

inline ActorShooter::ActorShooter() {
    memset(this, 0, sizeof(*this));
    field374 = -1;
}

// JP 1.00a, 0x00415A70: construct the actor, then bind its first script.
EnemyActor::EnemyActor(const char *subName) {
    memset(&data, 0, sizeof(data));
    reinterpret_cast<LfaEclVm *>(this)->Reset();
    data.vm = this;
    data.relativePosition.duration = 0;
    data.absolutePosition.duration = 0;
    data.relativePolar.duration = 0;
    data.absolutePolar.duration = 0;
    data.relativeOrbit.duration = 0;
    data.absoluteOrbit.duration = 0;
    data.relativeEllipse.duration = 0;
    data.absoluteEllipse.duration = 0;
    data.hitSound = -1;
    data.deathScript = 0;
    memset(&data.absolute, 0, sizeof(data.absolute));
    memset(&data.relative, 0, sizeof(data.relative));
    memset(&data.current, 0, sizeof(data.current));
    SetActorExtents(data.hitbox, data.bossSlot, 24.0f);
    data.listEntry.owner = this;
    data.listEntry.next = NULL;
    data.listEntry.prev = NULL;
    DropArea &drops = data.drops;
    memset(&drops, 0, sizeof(drops));
    drops.radiusY = 32.0f;
    drops.mainItem = 0;
    drops.radiusX = 32.0f;
    StartActorTimer(data.age);
    StartActorTimer(data.age2);
    StartActorTimer(data.damageProtection);
    StartActorTimer(data.collisionProtection);
    data.layer = 1;
    onDeath = NULL;
    data.deathSub = NULL;
    ActorManagerState *manager = reinterpret_cast<ActorManagerState *>(g_EspEnemyManager);
    id = manager->nextId;
    manager->lastId = manager->nextId;
    if (++manager->nextId == 0)
        ++manager->nextId;
    resource = manager->script;
    activeContext->curInstr = reinterpret_cast<EclRunInstr *>(resource->FindSub(subName));
    activeContext->time = 0.0f;
    data.hp.flags14 &= ~2u;
    data.hp.hp = 0;
    data.hp.field04 = 0;
    data.hp.field08 = 0;
    for (int i = 0; i < 8; ++i) {
        data.interrupts[i].hp = -1;
        data.interrupts[i].time = -1;
        data.interrupts[i].hpSub = NULL;
    }
    for (int i = 0; i < 16; ++i)
        data.animationParents[i] = -1;
}
}
