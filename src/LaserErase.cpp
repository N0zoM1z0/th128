#include "LaserErase.hpp"
#include "LowFpuWaveA.hpp"
#include "OpusWave09.hpp"
#include "Supervisor.hpp"

namespace th128 {
int LaserEraseView::Erase(int, int) { return 0; }

namespace {
// Effect cursor of the beam: the first sample and the 16-pixel stride. Separate
// locals: wrapping them in one aggregate aligns the frame.
__forceinline void StartBeamWalk(ZunVec3 &step, ZunVec3 &point,
    const LaserEraseView &laser, float distance) {
    step.SetPolarXY(laser.angle, distance);
    step.z = 0.0f;
    const CoreFloat3 first = {step.x + laser.position.x,
        step.y + laser.position.y, laser.position.z + step.z};
    point = reinterpret_cast<const ZunVec3 &>(first);
    step += step;
}

inline bool IsOnPlayfield(const ZunVec3 &point, float halfWidth, float halfHeight) {
    if (point.x + halfWidth <= -192.0 || point.x - halfWidth >= 192.0)
        return false;
    if (point.y + halfHeight <= 0.0 || point.y - halfHeight >= 448.0)
        return false;
    return true;
}

__forceinline void SpawnEraseEffect(int color, const ZunVec3 &point) {
    g_LaserEffectOwner->animations->Create(23, color * 2 + 4,
        reinterpret_cast<const CoreFloat3 *>(&point));
}

// The curve slot carries the whole effect creation in line: the body of
// EnemyWorldAnimationResource::Create with its state and position known.
__forceinline AnmId SpawnEraseEffectInline(int script, const ZunVec3 &point) {
    EnemyWorldAnimationResource *const animations = g_LaserEffectOwner->animations;
    g_Supervisor.EnterCriticalSection(9);
    ++animations->activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    vm->scriptState = 23;
    vm->stateFlags |= 2U;
    vm->position.x = (float)((double)point.x + 128.0 + 192.0);
    vm->position.y = (float)((double)point.y + 16.0);
    vm->position.z = point.z;
    reinterpret_cast<AnmResource *>(animations)->BindVmScript(vm, script);
    const AnmId id = vm->RegisterWorldVmAtTail();
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}
}

int LaserLineErase::Erase(int, int skipProtected) {
    if (skipProtected != 0 && protection != 0)
        return 0;
    float distance = 8.0f;
    int count = 0;
    ZunVec3 step, point;
    StartBeamWalk(step, point, *this, distance);
    while (distance + 8.0 < length) {
        ++count;
        SpawnEraseEffect(color, point);
        point += step;
        distance = static_cast<float>(distance + 16.0);
    }
    state = 1;
    return count;
}

int LaserInfiniteErase::Erase(int, int skipProtected) {
    if (skipProtected != 0 && protection != 0)
        return 0;
    float distance = 8.0f;
    int count = 0;
    ZunVec3 step, point;
    StartBeamWalk(step, point, *this, distance);
    while (distance + 8.0 < length) {
        ++count;
        if (IsOnPlayfield(point, 16.0f, 16.0f))
            SpawnEraseEffect(color, point);
        point += step;
        distance = static_cast<float>(distance + 16.0);
    }
    state = 1;
    return count;
}

int LaserCurveErase::Erase(int, int skipProtected) {
    if (skipProtected != 0 && protection != 0)
        return 0;
    LaserCurveSample *sample = samples;
    for (int index = 0; index < sampleCount; ++sample, ++index) {
        const ZunVec3 point = sample->position;
        if (index % 3 == 0)
            SpawnEraseEffectInline(color * 2 + 4, point);
    }
    state = 1;
    return 0;
}
}
