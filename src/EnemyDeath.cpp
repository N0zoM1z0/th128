#include "EnemyDeath.hpp"
#include "LowFpuWaveA.hpp"
#include "OpusWave09.hpp"
#include "Rng.hpp"
#include "Supervisor.hpp"

#include <string.h>

namespace th128 {
struct EnemyDeathOwner {
    EclRunVm ecl;                                 // +0000
    void (__thiscall *onDeath)(EnemyDeathOwner *); // +11BC
    unsigned char unknown11C0[0x11FC - 0x11C0];
    EnemyDropPosition position;                   // +11FC
    unsigned char unknown1208[0x501C - 0x1208];
    DropArea drops;                               // +501C
    int deathSound, deathScript, deathResource;    // +5050
    unsigned char unknown505C[0x5160 - 0x505C];
    const char *deathSub;                          // +5160
};
typedef char EnemyDeathPositionOffset[(offsetof(EnemyDeathOwner, position) == 0x11FC) ? 1 : -1];
typedef char EnemyDeathDropOffset[(offsetof(EnemyDeathOwner, drops) == 0x501C) ? 1 : -1];
typedef char EnemyDeathSoundOffset[(offsetof(EnemyDeathOwner, deathSound) == 0x5050) ? 1 : -1];
typedef char EnemyDeathSubOffset[(offsetof(EnemyDeathOwner, deathSub) == 0x5160) ? 1 : -1];

int FinishEnemyFrameDeath(EclRunVm *vm) {
    EnemyDeathOwner *enemy = reinterpret_cast<EnemyDeathOwner *>(vm);
    if (enemy->deathSound >= 0)
        g_SoundManager.PlaySfxWithPan(enemy->deathSound, enemy->position.x);
    if (enemy->deathScript >= 0) {
        EnemyWorldAnimationResource *const *resources =
            reinterpret_cast<EnemyWorldAnimationResource *const *>(
                reinterpret_cast<const char *>(g_EnemyFrameManager) + 0x80);
        resources[enemy->deathResource]->Create(4, enemy->deathScript,
            reinterpret_cast<const CoreFloat3 *>(&enemy->position));
    }
    if (enemy->drops.mainItem != 0)
        enemy->position.CreateItem(enemy->drops.mainItem, -1.5707963705062866f, 2.2f);
    enemy->position.Emit(&enemy->drops);
    enemy->drops.mainItem = 0;
    int oldGauge = g_Ow9Game.iceGauge;
    g_Ow9Game.iceGauge += 300;
    if (g_Ow9Game.iceGauge > 10000) g_Ow9Game.iceGauge = 10000;
    if (oldGauge < 10000 && g_Ow9Game.iceGauge >= 10000)
        g_SoundManager.PlaySfx(0x4A);
    if (oldGauge < 3000 && g_Ow9Game.iceGauge >= 3000)
        g_SoundManager.PlaySfx(0x49);
    if (enemy->deathSub != NULL) {
        reinterpret_cast<EclHostClean *>(vm)->FreeList();
        reinterpret_cast<LfaEclVm *>(vm)->Reset();
        vm->activeContext->curInstr = vm->resource->FindSub(enemy->deathSub);
        vm->activeContext->time = 0.0f;
        vm->RunAllContexts(0.0f);
        enemy->deathSub = NULL;
    }
    if (enemy->onDeath != NULL) enemy->onDeath(enemy);
    return 1;
}

AnmId EnemyWorldAnimationResource::Create(int state, int script,
    const CoreFloat3 *position) {
    g_Supervisor.EnterCriticalSection(9);
    ++activeVmCount;
    AnmVm *vm = AllocateAnmVm();
    if (state >= 0) vm->scriptState = state;
    vm->stateFlags |= 2U;
    struct WorldCreateResult {
        AnmId id;
        ZunVec3 origin;
    } result;
    if (position == NULL) {
        result.origin.x = 0.0f;
        result.origin.y = 0.0f;
        result.origin.z = 0.0f;
        vm->position = result.origin;
    } else {
        vm->position.x = (float)((double)position->x + 128.0 + 192.0);
        vm->position.y = (float)((double)position->y + 16.0);
        vm->position.z = position->z;
    }
    reinterpret_cast<AnmResource *>(this)->BindVmScript(vm, script);
    result.id = vm->RegisterWorldVmAtTail();
    AnmId id = result.id;
    g_Supervisor.LeaveCriticalSection(9);
    return id;
}
}

namespace th128 {
extern Rng g_SceneCalcRng;
namespace {
inline float SignedRandom() {
    return (float)((float)g_SceneCalcRng.GetU32() * (2.0 / 4294967296.0) - 1.0);
}
}
void EnemyDropPosition::Emit(DropArea *area) const {
    float angle = (float)((double)SignedRandom() * (double)3.14159265358979323846f);
    int *const counts = area->counts;
    int *count = counts;
    for (int kind = 0; kind < 9; ++kind, ++count) {
        for (int item = 0; item < *count; ++item) {
            EnemyDropPosition point;
            point.SetEllipseOffset(angle, area->radiusX, area->radiusY);
            const float random = (float)((float)g_SceneCalcRng.GetU32() / 4294967296.0);
            const float scale = (float)((double)random * 0.5 + 0.5);
            const float originX = x;
            const float originY = y;
            point.x *= scale;
            point.y *= scale;
            point.x = originX + point.x;
            point.y = originY + point.y;
            point.z = (float)((double)z + 0.0);
            point.CreateItem(kind + 1, -1.5707963705062866f, 2.2f);
            const float jitter = (float)((double)SignedRandom() *
                (double)3.14159265358979323846f);
            angle = EclRunNormalizeAngle((float)((double)angle +
                (double)1.57079632679489661923f + (double)jitter * 0.25));
        }
    }
    memset(counts, 0, sizeof(area->counts));
}
void EmitAllEnemyDrops(DropArea *area, const EnemyDropPosition *position) {
    if (area->mainItem != 0)
        position->CreateItem(area->mainItem, -1.5707963705062866f, 2.2f);
    position->Emit(area);
    area->mainItem = 0;
}

void EnemyDropPosition::SetEllipseOffset(float angle, float radiusX, float radiusY)
{
    // JP 1.00a 0x0041F7C0: the original FSINCOS sequence writes XY, not Z.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul radiusX
        fstp dword ptr [eax]
        fmul radiusY
        fstp dword ptr [eax + 4]
    }
}
}
