#include "../src/PlayerShotPool.hpp"
#include "../src/PlayerUpdate.hpp"

namespace th128 {
int __fastcall SpawnPlayerShotBurst(ShotUpdatePlayer *, PlayerShotSlot *, int);
}

// The original definition table refers to this callback by address. Keep it
// live alongside the actual active-update caller of the cadence routine.
typedef int (__fastcall *ShotBurstCallback)(th128::ShotUpdatePlayer *, th128::PlayerShotSlot *, int);
typedef int (__fastcall *PlayerCallback)(void *);
extern "C" PlayerCallback __stdcall PlayerActiveSystemProbe(AnmResource *resource,
    const ZunVec3 *position, int script, int state, unsigned int flags, th128::ShotUpdateShot *shot);

struct ShotProbeResults {
    ShotBurstCallback burst;
    th128::Ow2Gauge *gauge;
    int rank;
};

extern "C" PlayerCallback __stdcall PlayerShotEmissionProbe(ShotProbeResults *results,
    AnmResource *resource, const ZunVec3 *position, int script, int state, unsigned int flags,
    th128::ShotUpdateShot *shot) {
    results->burst = &th128::SpawnPlayerShotBurst;
    // Keep GetRank usable with a runtime receiver as in the item context.
    results->rank = results->gauge->GetRank();
    return PlayerActiveSystemProbe(resource, position, script, state, flags, shot);
}
