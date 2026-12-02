#include "FreezePulseStart.hpp"
#include "SoundManager.hpp"
extern "C" AnmId __stdcall FreezePulseStartProbe(th128::FreezePulse *pulse,
    const CoreFloat3 *position, AnmManager *manager, AnmId id,
    th128::EnemyWorldAnimationResource *resource, int state, int script, int sound)
{
    if (manager->GetVmById(id) != 0) pulse->Start(position);
    th128::StartAvailableFreezePulse(position);
    g_SoundManager.PlaySfxWithPan(sound, position->x);
    th128::g_FreezeTrackedAreaManager->Create(
        reinterpret_cast<const ZunVec3 *>(position), position->z, state, script);
    return resource->Create(state, script, position);
}
